#include "oled.h"
#include "spi.h"
#include "string.h"
#include "font.h"
#include "dzk.h"
#include "pic.h"


/************************************************************************************
函数功能：OLED引脚初始化
硬件接口：
	OLED_CS   -------- PA15(失能JTAG),片选引脚，低电平有效
	OLED_RES  -------- PA12,复位引脚,低电平有效
	OLED_D/C  -------- PA11,数据命令选择引脚,低电平发送命令，高电平发送数据
	OLED_SCLK -------- PB13,SPI时钟引脚
	OLED_MOSI -------- PB15,SPI输出引脚
************************************************************************************/
void OLED_Pin_Init(void)
{	
	GPIO_InitTypeDef GPIO_InitStructure;
	//OLED片选引脚初始化
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO,ENABLE);    //开启A口时钟,辅助功能IO时钟
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);	 					//改变PA15管脚映射， 关闭JTAG，使能SW
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;  							//推挽输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15; 									//引脚
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;  							//速度为50MHZ
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	GPIO_SetBits(GPIOA, GPIO_Pin_15);  											//初始化电平状态高电平
	//OLED复位引脚初始化
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;						//推挽输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;								//引脚
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 						//速度为50MHZ
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	GPIO_SetBits(GPIOA,GPIO_Pin_12);									//初始化电平状态高电平
	//OLED数据命令选择引脚初始化
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;  					//推挽输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;  						//引脚
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;  						//速度为50MHZ
	GPIO_Init(GPIOA, &GPIO_InitStructure);
}

/****************************************************************************
函数功能：发送命令函数
函数参数：
	Command ：要发送的命令
****************************************************************************/
void Oled_WriteCom(u8 Command)
{
	SPI2_SetOLEDMode();
	OLED_DC_L();              						//数据/命令选择管脚拉低，表示发送的是命令
	OLED_CS_L();               						//片选管脚拉低，选中OLED
	SPI_Read_Write_Byte(Command);  				//发送命令
	while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_BSY) == SET);
	OLED_CS_H();	             						//片选管脚拉高 
}
/****************************************************************************
函数功能：发送数据函数
函数参数：
	Data ：要发送的数据
*****************************************************************************/
void Oled_WriteData(u8 Data)
{
	SPI2_SetOLEDMode();
	OLED_DC_H();             							//数据/命令选择管脚拉高，表示发送的是数据
	OLED_CS_L();             							//片选管脚拉低，选中OLED
	SPI_Read_Write_Byte(Data);   					//发送数据
	while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_BSY) == SET);
	OLED_CS_H();             							//片选管脚拉高
}
/****************************************************************************
函数功能：OLED屏初始化
函数参数：无
*****************************************************************************/
void OLED_Init(void)
{
	OLED_Pin_Init();
	SPI_2_Init();
	Oled_WriteCom(0xAE);                    /*display off*/ 
	Oled_WriteCom(0x02);                    /*set lower column address*/ 
	Oled_WriteCom(0x10);                    /*set higher column address*/ 
	Oled_WriteCom(0x40);                    /*set display start line*/ 
	Oled_WriteCom(0xB0);                    /*set page address*/ 
	Oled_WriteCom(0x81);                    /*contract control*/ 
	Oled_WriteCom(0xBF);                    /*128*/ 
	Oled_WriteCom(0xA1);                    /*set segment remap  左右翻转*/ 
	Oled_WriteCom(0xA6);                    /*normal / reverse*/ 
	Oled_WriteCom(0xA8);                    /*multiplex ratio*/ 
	Oled_WriteCom(0x3F);                    /*duty = 1/64*/ 
	Oled_WriteCom(0xad);                    /*set charge pump enable*/ 
	Oled_WriteCom(0x8a);                    /* 0x8a ??VCC */ 
	Oled_WriteCom(0x32);                    /*0X30---0X33 set VPP 8V */ 
	Oled_WriteCom(0xC8);                    /*Com scan direction*/ 
	Oled_WriteCom(0xD3);                    /*set display offset*/ 
	Oled_WriteCom(0x00);                    /* 0x20 */ 
	Oled_WriteCom(0xD5);                    /*set osc division*/ 
	Oled_WriteCom(0x80);                    
	Oled_WriteCom(0xD9);                    /*set pre-charge period*/ 
	Oled_WriteCom(0x22);                    /*0x22*/ 
	Oled_WriteCom(0xDA);                    /*set COM pins*/ 
	Oled_WriteCom(0x12);                    
	Oled_WriteCom(0xdb);                    /*set vcomh*/ 
	Oled_WriteCom(0x40);                    
	Oled_WriteCom(0x8D);                    
	Oled_WriteCom(0x14);
	Oled_WriteCom(0xAF); 										/*display ON*/ 
	OLED_Clear(0,0,127,7);									//清屏函数
}

/**************************************************************************
函数功能：OLED清屏函数 
参数说明：
		x0、x1：X轴的起始、结束坐标，x的范围0～127，
		y0、y1：Y轴的起始、结束坐标，y为页的范围0～7
***************************************************************************/
void OLED_Clear(u8 x0,u8 y0,u8 x1, u8 y1)
{
	u8 x,y;

	for(y = y0;y <= y1;y++)
	{
		OLED_SetPos(x0,y);
		for(x = x0;x <= x1;x++)
		{
			Oled_WriteData(0x00);    //写入数据0，清屏	    	
		}
	}
}

/*************************************************************************
函数功能：OLED设置像素点函数 
参数说明：
		x：像素点的X轴坐标，x的范围0～127，
		y：像素点的Y轴坐标，y为页的范围0～7
返回值：无
**************************************************************************/
void OLED_SetPos(u8 x, u8 y) 
{ 
	x += 2;       //OLED原点对应SH1106的原点偏移2个像素点
	
	Oled_WriteCom(0xB0 + y);
	Oled_WriteCom(((x & 0xf0) >> 4)| 0x10);
	Oled_WriteCom((x & 0x0f) | 0x00); 
} 


/*************************************************************************************
函数功能：OLED显示任意大小字符函数 
参数说明：
		Page： 写入字符的页地址
		Colum：写入字符的行地址
		Str：  需要写入的字符数据
**************************************************************************************/
void OLED_8x16_Ascii_Disp(int Page,int Colum,char Str)
{
	u8 Buff[16];                //存放显示字符的字模
	u8 i = 0,j;
	
	/* 处理要显示的字符字模 */
	Str = Str - 32;                               //得到Ascill码值的偏移量
	memcpy((char *)Buff, &AsciII[Str * 16], 16);  //把需要显示的字模赋值到buff数组
	
	/* 显示字符字模 */
	for(i = 0;i < (16 / 8); i++)   //  一个字符占两页
	{
		OLED_SetPos(Colum,Page + i); 
		for(j = 0;j < 8; j++) 
		{
		  Oled_WriteData( Buff[j + 8 * i] );
		}
	}
	
}

/************************************************************************************
函数功能：OLED显示任意大小字符串函数
参数说明：
		Page： 写入字符的页地址
		Colum：写入字符的行地址
		Str：  需要写入的字符串数据
*************************************************************************************/
void OLED_8x16_String_Disp(u8 Page,u8 Colum,char *Str)
{
	while( *Str != '\0') 
	{
		OLED_8x16_Ascii_Disp(Page,Colum,*Str);
		Colum += 8;
		Str++;
	}	
}


/****************************** OLED显示中文汉字函数 ******************************
参数说明  ：   
Page： 写入汉字的页地址
Colum：写入汉字的行地址
Str：  需要写入的汉字数据字模
取模方式：阴码 + 逆向 + 列行式 +C51格式
**********************************************************************************************************/ 
void OLED_16x16_CHinese_Disp(int Page, int Colum, const unsigned char *Font)
{
	u8 Buff[32] = {0};
	u8 i,j;

	/* 读取字模数据 */
	memcpy((char *)Buff,Font, 32);
	
	/* OLED液晶屏显示 */
	for(i = 0; i < 16 / 8; i++)                
	{
		OLED_SetPos(Colum,Page + i);
		for(j = 0; j < 16; j++)
		{
			Oled_WriteData(Buff[16 * i + j]);
		}
	}
}


/**********************************************************************************************************
函数名    ：   OLED_drawBMP
功能描述  ：   功能描述：显示显示BMP图片128×64起始点坐标(x,y),x的范围0～127，y为页的范围0～7
参数说明  ：
返回值说明：   none
取模方式：
	阴码 + 逆向 + 列行式 +C51格式
**********************************************************************************************************/ 
void OLED_DrawBMP(u8 x0, u8 y0,u8 x1, u8 y1,const u8 BMP[])
{
	unsigned int j = 0;
	unsigned char x,y;

	for(y = y0; y < y1;y++)
	{
		OLED_SetPos(x0,y);
		for(x = x0; x < x1; x++)
		{
			Oled_WriteData(BMP[j++]);	    	
		}
	}
} 


/************************************** OLED混合显示函数 **************************************
功  能：在OLED液晶屏混合显示汉字和字符
参  数：Page： 写入汉字的页地址
		Colum：写入汉字的列地址
		Str：  需要写入的汉字数据字模
		Width：字符字体的宽度
		High： 字符字体的高度（高度必须是8的倍数）
返回值：无
备注:显示没有取模的汉字，汉字是显示不出来的，添加新汉字的方法：
1、取模16x16汉字(阴码、列行式、逆向)
2、将取模好的好的数据粘贴到dzk.h文件的DZK[]数组最后
3、在Hz_Index[]数组后面加上取模数据的对应汉字
4、更改dzk.h文件中GB16_NUM宏定义的数值，这个宏的值就是Hz_Index[]中总的汉字个数
************************************************************************************************/
void OLED_Dis_String(u8 Page, u8 Colum, const unsigned char *Str)
{
	u32 i;
	
	while (*Str != '\0')
	{
		if(*Str >= ' ' && *Str <= '~')                 
		{
			if( Colum >= (128 - 8) )
			{
				Colum = 0;
				Page += 2;
			}
			OLED_8x16_Ascii_Disp(Page,Colum,*Str);    
			Colum += 8;
			Str++;                                 
		}
		else if(*Str >= 0xA1 && *Str <= 0xFE)
		{
			if( Colum >= (128 - 16) )
			{
				Colum = 0;
				Page += 2;
			}
			for (i = 0; i < GB16_NUM; i++)                                      
			{
				if ( (*Str == Hz_Index[i*2]) && (*(Str+1) == Hz_Index[i*2+1]) )
				{
					OLED_16x16_CHinese_Disp(Page, Colum,&DZK[i * 32]);
					Colum += 16;
					Str+=2;
					break;
				}
			}
		}
		else
		{
			break;
		}
	}
}









