#include "oled.h"
#include "spi.h"
#include "time.h"
#include "string.h"
#include "font.h"
#include "w25qxx.h"


/************************* OLED管脚初始化函数 ***********************
PA15---D/C -----通用功能--数据/命令
PA4----RES -----通用功能
PB7---CS ------通用推挽功能
PB13--SCL -----复用推挽功能
PB15--MOSI ----复用推挽功能
注意：PA15管脚的默认功能是JTDI，需要对此管脚进行重映射成普通GPIO端口
*******************************************************************/
void OLED_IO_Init(void)
{
	GPIO_InitTypeDef  GPIO_InitStruct;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |RCC_APB2Periph_GPIOB,ENABLE);

	//重映射----寄存器
//	RCC->APB2ENR |= 1<<0;  //开启AFIO时钟
//	AFIO->MAPR |= 2<<24;  //关闭JTAG,启用SW
	//重映射----库函数
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);  //开启AFIO时钟
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE); //关闭JTAG,启用SW
	
	//PA15  PA4-------通用推挽输出
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_15 | GPIO_Pin_4;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;   //通用推挽输出
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);

	//PB7-------通用推挽输出
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_7;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;  //通用推挽输出
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	//PB13  PB15-------复用推挽输出
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_15;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;   //复用推挽输出
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	
}

/************************* OLED写命令函数 ***********************/
void OLED_WriteCom(u8 Command)
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_15);       //拉低数据/命令选择管脚(D/C)，低电平表示要操作命令
	GPIO_ResetBits(GPIOB,GPIO_Pin_7);           //拉低/CS片选管脚，使能器件
	SPI2_Read_Write_Byte(Command);  //发送命令数据
	GPIO_SetBits(GPIOB,GPIO_Pin_7);         //拉高/CS片选管脚，结束通信
}

/************************* OLED写数据函数 ***********************/
void OLED_WriteData(u8 Data)
{
	GPIO_SetBits(GPIOA,GPIO_Pin_15);         //拉高数据/命令选择管脚(D/C)，高电平表示要操作数据
	GPIO_ResetBits(GPIOB,GPIO_Pin_7);           //拉低/CS片选管脚，使能器件
	SPI2_Read_Write_Byte(Data);      //发送命令数据
	GPIO_SetBits(GPIOB,GPIO_Pin_7);          //拉高/CS片选管脚，结束通信
}


/************************* OLED初始化函数 ***********************/
void OLED_Init(void)
{	
	OLED_IO_Init();  
	SPI_2_Init();

	//复位管脚  BSRRL  BSRRH
	GPIOA->BSRR = 1 << 4;  //可以写0页可以写1
	TIM3_ms(500);
	GPIOA->BRR = 1 << 4;   //写0
	TIM3_ms(500); 
	GPIOA->BSRR = 1 << 4;;
	TIM3_ms(500);
	
	OLED_WriteCom(0xAE); /*display off*/ 

	OLED_WriteCom(0x02); /*set lower column address*/ 
	OLED_WriteCom(0x10); /*set higher column address*/ 

	OLED_WriteCom(0x40); /*set display start line*/ 

	OLED_WriteCom(0xB0); /*set page address*/ 

	OLED_WriteCom(0x81); /*contract control*/ 
	OLED_WriteCom(0xBF); /*128*/ 

	OLED_WriteCom(0xA1); /*set segment remap  左右翻转*/ 

	OLED_WriteCom(0xA6); /*normal / reverse*/ 

	OLED_WriteCom(0xA8); /*multiplex ratio*/ 
	OLED_WriteCom(0x3F); /*duty = 1/64*/ 

	OLED_WriteCom(0xad); /*set charge pump enable*/ 
	OLED_WriteCom(0x8a); /* 0x8a ??VCC */ 

	OLED_WriteCom(0x32); /*0X30---0X33 set VPP 8V */ 

	OLED_WriteCom(0xC8); /*Com scan direction*/ 

	OLED_WriteCom(0xD3); /*set display offset*/ 
	OLED_WriteCom(0x00); /* 0x20 */ 

	OLED_WriteCom(0xD5); /*set osc division*/ 
	OLED_WriteCom(0x80); 

	OLED_WriteCom(0xD9); /*set pre-charge period*/ 
	OLED_WriteCom(0x22); /*0x22*/ 

	OLED_WriteCom(0xDA); /*set COM pins*/ 
	OLED_WriteCom(0x12); 

	OLED_WriteCom(0xdb); /*set vcomh*/ 
	OLED_WriteCom(0x40); 

	OLED_WriteCom(0x8D);
	OLED_WriteCom(0x14);


	OLED_WriteCom(0xAF); /*display ON*/ 

	OLED_Clear(0,0,127,7);  //把整个OLED液晶屏进行清屏
}
/*************************** OLED设置像素点函数 ***************************
参数说明：
x：像素点的X轴坐标，x的范围0～127，
y：像素点的Y轴坐标，y为页的范围0～7    121   0X82   0001 1000 
**************************************************************************/
void OLED_SetPos(unsigned char x, unsigned char y) 
{ //0010 0100 &  0000 1111=0000 0010  
	//x += 2;       //X---36    Y--2  0X20
	//发送的全部都是X轴和Y轴的指令 0xb2&0xf0 0xb0 >>4  0x0b | 0x10
	OLED_WriteCom(0xB0 + y);  //  0xB2   0x1B 0x02 
	OLED_WriteCom(((x & 0xf0) >> 4)| 0x10); //发送X轴命令的高位
	OLED_WriteCom((x & 0x0f)); //发送X轴命令的低位
}                    //0xb2 & 0x0f 0x02 

/****************************** OLED清屏函数 ******************************
参数说明：
x、x1：X轴的起始、结束坐标，x的范围0～127，
y、y1：Y轴的起始、结束坐标，y为页的范围0～7
B0-B7
***************************************************************************/
void OLED_Clear(u8 x0,u8 y0,u8 x1, u8 y1)
{
	u8 x,y;

	for(y = y0;y <= y1;y++)//循环所有页
	{
		OLED_SetPos(x0,y);//发命令
		for(x = x0;x <= x1;x++)//0-23
		{
			OLED_WriteData(0x00);//0011 0011
		}
	}
}


/*************************************************************************************
函数功能：OLED显示字符函数 
函数参数：
	Xpos：写入字符的列地址
	Ypos 写入字符的页地址
	Str：  需要显示的字符数据  ‘ ’---32
'0'和48概念是一样的，无论传输的是谁最终都是按照ASCII码的方式进行计算运行
**************************************************************************************/
void OLED_8X16_Ascii_Disp(int Xpos,int Ypos,char Str)
{
	char Buff[16];                //存放显示字符的字模
	u8 i = 0,j;
	
	/* 处理要显示的字符字模 */
	Str = Str - 32;   //因为我们取的字模是从32开始，32表示ASCII
//从第二个参数的地址开始复制数据，复制第三个参数个，然后将复制的内容放在第一个参数里面
	memcpy(Buff, &AsciII[Str * 16],16);  //把需要显示的字模赋值到buff数组
	//8*16---字符的像素点有8*16个bit，---一个字符有16个字节
	/* 显示字符字模 */
	//0x00,0xE0,0x10,0x08,
	//0x08,0x10,0xE0,0x00,---2
	//0x00,0x0F,0x10,0x20,
	//0x20,0x10,0x0F,0x00,/*"0",0*/---3
	for(i = 0;i < (16 / 8); i++)//计算一共需要几页
	{  //1,2  0x01   0x10  0x01
		OLED_SetPos(Xpos,Ypos + i); 
		for(j = 0;j < 8; j++)
		{
		  OLED_WriteData( Buff[j + 8 * i] );
		}
	}
	
}

/*************************************************************************************
函数功能：OLED显示字符串函数 
参数说明：
	Xpos： 写入字符的列地址
	Ypos： 写入字符的页地址
	Str：  需要写入的字符串数据
*************************************************************************************/
void OLED_String_Disp(u8 Xpos,u8 Ypos,char *Str)
{
	while( *Str != '\0') 
	{
		OLED_8X16_Ascii_Disp(Xpos,Ypos,*Str);
		Xpos += 8;
		Str++;
	}	
}

/*********************************************************************************
函数功能： OLED显示中文汉字函数 
参数说明  ：   
Page： 写入汉字的页地址
Colum：写入汉字的行地址
Str：  需要写入的汉字数据字模   
Num：  需要显示字模中的第几个汉字
***********************************************************************************/ 
void OLED_16X16_CHinese_Disp(int Xpos,int Ypos,  const char *Font,u8 Num)
{
	u8 Buff[32] = {0};
	u8 i,j,size;

	/* 读取字模数据 16*16/8*/ 
	memcpy(Buff,&Font[Num * 32],32);  //读取一个汉字的字模
	
	/* OLED液晶屏显示 */ //8：因为一页有8个点
	for(i = 0; i < 16 / 8; i++)   //16:代表汉字的大小高度是16             
	{
		OLED_SetPos(Xpos,Ypos + i);//发送坐标命令
		for(j = 0; j < 16; j++)
		{
			OLED_WriteData(Buff[16 * i+ j]);//15+16=31
		}
	}
}

/**********************************************************************************************************
* 函数名    ：   OLED_drawBMP
* 功能描述  ：   功能描述：显示显示BMP图片128×64起始点坐标(x,y),x的范围0～127，y为页的范围0～7
* 参数说明  ：
x0,y0:起始坐标
x1,y1:宽，高
BMP：要显示的图片
* 返回值说明：   none
**********************************************************************************************************/ 
void OLED_DrawBMP(u8 x0, u8 y0,u8 x1, u8 y1,u8 BMP[])
{
	unsigned int j = 0;
	unsigned char x,y;  //0,0,128,7,pic
	//y0:y轴的起始坐标  y1：高  64*64
	for(y = y0; y < y1;y++)//y = 0; y < 7; y++
	{//x0：X轴的起始坐标
		OLED_SetPos(x0,y); //发送操作X,Y指令
		for(x = x0; x < x1; x++) //X = 0;X < 64;X++
		{
			OLED_WriteData(BMP[j++]);	    	
		}
	}
} 

 
/****************************** OLED显示中文汉字函数 ******************************
参数说明  ：   
Page： 写入汉字的页地址
Colum：写入汉字的行地址
Str：  需要写入的汉字数据字模
Num：  需要显示字模中的第几个汉字
Width：字符字体的宽度
High： 字符字体的高度（高度必须是8的倍数） "你"
OLED_CHinese_Disp_W25QXX(1,2,"你")
***********************************************************************************/ 
void OLED_CHinese_Disp_W25QXX(int Xpos,int Ypos,  const char *Font)
{
	char Buff[32] = {0};
	u8 i,j;

	/* 读取字模数据 *///16*16/8=32
	Read_Data((((*Font-0xa1)*94 + (*(Font+1)-0xa1))*32),32,Buff);  //读取一个汉字的字模
	
	/* OLED液晶屏显示 */
	for(i = 0; i < 16 / 8; i++)                
	{
		OLED_SetPos(Xpos,Ypos + i);
		for(j = 0; j < 16; j++)
		{
			OLED_WriteData(Buff[16 * i + j]);
		}
	}
}






/****************************** OLED混合显示函数 ******************************
参数说明  ：   
Page： 写入汉字的页地址（y轴坐标0-7）
Colum：写入汉字的行地址(x轴坐标0-127)
Str：  需要显示的数据
******************************************************************************/ 
void OLED_Display( int Xpos,int Ypos, u8 *Font)
{
	while( *Font != '\0')  //"s456klGJ.你sd你好"
	{
		if( *Font >= ' ' && *Font <= '~' )           //ascii字符
		{
			if( Xpos >= (128 - 8) )  //自动换行
			{
				Xpos = 0;  
				Ypos += 2;  //由于汉字是16*16，所以页偏移2页
			}//
			OLED_8X16_Ascii_Disp(Xpos,Ypos,*Font);
			Xpos += 8;
			Font++;
		}
		else if( *Font >= 0xA1 && *Font <= 0xF7 )      //汉字
		{
			if( Xpos >= (128 - 16) )
			{
				Xpos = 0;
				Ypos += 2;
			}
			OLED_CHinese_Disp_W25QXX(Xpos, Ypos,(const char*)Font);
			Xpos += 16;
			Font += 2;
			
		}
		else
		{
			break;
		}	
	}
}


