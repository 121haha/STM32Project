#include "lcd.h"
#include "font.h"
#include "string.h"
#include "dzk.h"
/*************************************************************************
函数功能：在LCD液晶屏上画一个像素点
参数：
	Xpos:x轴坐标
	Ypos:y轴坐标
	Color:像素点的颜色
返回值：无
*************************************************************************/
void LCD_Draw_Point(u16 Xpos,u16 Ypos,u16 Color )
{
	LCD_ILI9341_CMD(0X2A);					//发送命令，设置X轴坐标
	LCD_ILI9341_Parameter((Xpos&0XFF00)>>8);	//发送起始坐标的高8位
	LCD_ILI9341_Parameter((Xpos&0X00FF));		//发送起始坐标的低8位
	LCD_ILI9341_Parameter((Xpos&0XFF00)>>8);	//发送结束坐标的高8位
	LCD_ILI9341_Parameter((Xpos&0X00FF));		//发送结束坐标的低8位
	
	LCD_ILI9341_CMD(0X2B);					//发送命令，设置Y轴坐标
	LCD_ILI9341_Parameter((Ypos&0XFF00)>>8);	//发送起始坐标的高8位
	LCD_ILI9341_Parameter((Ypos&0X00FF));		//发送起始坐标的低8位
	LCD_ILI9341_Parameter((Ypos&0XFF00)>>8);	//发送结束坐标的高8位
	LCD_ILI9341_Parameter((Ypos&0X00FF));		//发送结束坐标的低8位
	
	LCD_ILI9341_CMD(0x2c);  //设置颜色
	LCD_ILI9341_Parameter(Color);		//输入像素点的颜色
}

/*************************************************************************
函数功能：设置将要显示的图像的块区域
参数
	SX：起始X轴坐标
	EX：结束X轴坐标
	SY：起始Y轴坐标
	EY：结束Y轴坐标
返回值：无
*************************************************************************/
void LCD_SetDrawBlock(u16 SX,u16 EX,u16 SY,u16 EY )
{

	LCD_ILI9341_CMD(0X2A);					//发送命令，设置X轴坐标
	LCD_ILI9341_Parameter((SX&0XFF00)>>8);	//发送起始坐标的高8位
	LCD_ILI9341_Parameter((SX&0X00FF));		//发送起始坐标的低8位
	LCD_ILI9341_Parameter((EX&0XFF00)>>8);	//发送结束坐标的高8位
	LCD_ILI9341_Parameter((EX&0X00FF));		//发送结束坐标的低8位
	
	LCD_ILI9341_CMD(0X2B);					//发送命令，设置Y轴坐标
	LCD_ILI9341_Parameter((SY&0XFF00)>>8);	//发送起始坐标的高8位
	LCD_ILI9341_Parameter((SY&0X00FF));		//发送起始坐标的低8位
	LCD_ILI9341_Parameter((EY&0XFF00)>>8);	//发送结束坐标的高8位
	LCD_ILI9341_Parameter((EY&0X00FF));		//发送结束坐标的低8位
}
/************************************************************************************
函数功能：显示16x16字符函数
参数：
	Xpos: x轴坐标
	Ypos：y轴坐标
	str：将要显示的字符
	Pcolor：字体颜色
	Bcolor：背景颜色
返回值：无' '
*************************************************************************************/
void LCD_Dis_16X16Ascill(u16 Xpos,u16 Ypos,char str,u16 Pcolor,u16 Bcolor)
{//16*16/8
	u8 x,y,i;
	char buff[32];     //存放显示字符的字模
	str =str-32;    //得到Ascill码值的偏移量
	/*把要显示的ASCILL码字模的数据保存到buff数组里面*/
	memcpy(buff,&Buff[str*32],32);//16*16/8
	/*设置字符的区域坐标*/
	LCD_SetDrawBlock(Xpos,(Xpos+16-1),Ypos,(Ypos+16-1));
	/*
	0x00,0x00,0x03,0x18,0x07,0x38,0x0C,0x60,0x10,0x80,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
	*/
	//LCD_Dis_16X16Ascill(10,20,'a',0xf800,RGB(255,255,255));
	/*发送设置颜色指令*/
	LCD_ILI9341_CMD(0X2C);	
	for(y = 0; y <16; y++)   //循环行
	{
		for(i = 0 ; i < 2 ; i++)  //一行有两个字节 16 * 16
		{   
			for(x = 0;x < 8;x++)  //判断一个字节的每一个位
			{ 
				if(buff[y*2+i] & (0x80>>x))
				{
					LCD_ILI9341_Parameter(Pcolor);   //显示字体颜色
				}
				else
				{
					LCD_ILI9341_Parameter(Bcolor);   //显示背景颜色
				}
			}
		}
	}
	
	
}

/************************************************************************************
函数功能：显示字符函数
参数：
	Xpos: x轴坐标
	Ypos：y轴坐标
	str：将要显示的字符
	Pcolor：字体颜色
	Bcolor：背景颜色
返回值：无' '
LCD_Dis_8X16Ascill(10,20,65,)
*************************************************************************************/
void LCD_Dis_8X16Ascill(u16 Xpos,u16 Ypos,char str,u16 Pcolor,u16 Bcolor)
{
	u8 x,y;
	char buff[16];     //存放显示字符的字模
	str =str-32;    //得到Ascill码值的偏移量
	//#---8*16/8 = 16BYTE 
	/*把要显示的ASCILL码字模的数据保存到buff数组里面*/
	memcpy(buff,&ascill[str*16],16);
	//把第二个参数的地址上的数据取第三个参数个放到第一个参数里面。
	//0x00,0x00,0x00,0x12,0x12,0x12,0x7E,0x24,0x24,0x24,0x7E,0x24,0x24,0x24,0x00,0x00,/*"#",35*/
 
	//8*16/8
	/*设置字符的区域坐标  10  ----17*/  
	LCD_SetDrawBlock(Xpos,(Xpos+8-1),Ypos,(Ypos+16-1));
	
	/*发送设置颜色指令*/
	LCD_ILI9341_CMD(0X2C);	
	for(y = 0; y <16; y++) //循环行
	{
		for(x = 0;x < 8;x++)  
		{  //0x12 &  01000 000
			if(buff[y] & (0x80>>x)) 
			{
				LCD_ILI9341_Parameter(Pcolor);   //显示字体颜色
			}
			else
			{
				LCD_ILI9341_Parameter(Bcolor);   //显示背景颜色
			}
		}
	}
	
	
}


/**********************************************************************************
功  能：LCD字符串显示函数
说 明 ：在LCD液晶屏显示一组8X16大小的字符串
参  数：xpos：x轴坐标
		ypos：y轴坐标
		*str： 显示的字符串
		pcolor：字符颜色
		bcolor：背景颜色
返回值：无
**********************************************************************************/
void LCD_Dis_8x16string(u16 xpos,u16 ypos,const char *str,u16 pcolor,u16 bcolor)
{
	while(*str!='\0')
	{
		if(xpos -8 > 240)
		{
			xpos = 0 ;
			ypos +=16;
		}
		LCD_Dis_8X16Ascill(xpos,ypos,*str,pcolor,bcolor);
		xpos = xpos + 8;  //偏移要显示的X坐标
		str = str + 1;    //偏移字符的地址
		
	}
}

/***************************************************************************
函数功能：图片显示函数
参数：
	x,y;图片的起始坐标
	High,Width:图片的高度和宽度
	p[]：需要显示的图片的数据数组
返回值：无
***************************************************************************/
void LCD_Picture(u16 x,u16 y,u16 Width,u16 High,const unsigned char * p)
{
	u16 x0,y0;
	/*设置图片的区域坐标*/
	LCD_SetDrawBlock(x,(x+Width-1),y,(y+High-1));
	
	/*设置颜色指令*/
	LCD_ILI9341_CMD(0X2C);
	
	/*循环画出图片上的每一个像素点   240*320*/
	for(y0 = 0; y0 < High; y0++) //循环行  320
	{//240*320
		for(x0 = 0;x0 < Width ; x0++) //循环列
		{ //0x0845  0x45  0x12  0x26
			LCD_ILI9341_Parameter((*p<<8)+*(p+1));   //LCD写数据函数是16位的，所以要将2个8位的像素合成一个16位的像素
			p = p+2;
		}
	}
}




/*****************************************************************************************
函数功能： 32X32汉字显示函数 
参数：
	Xpos：  X轴坐标
	Ypos：  Y轴坐标
	Str：   汉字字符串字模首元素地址
	Num： 	显示字符串字模中第几个汉字
	Pcolor：字体颜色
	Bcolor：背景颜色
返回值：无
LCD_Dis_32X32HZ（10,20，hanzi，1）
*****************************************************************************************/
void LCD_Dis_32X32HZ(unsigned int Xpos, unsigned int Ypos, char *Str, unsigned char Num, unsigned int Pcolor,unsigned int Bcolor)
{
	unsigned char buff[128];                                      //存放需要显示的字符字模
	unsigned char x,y,x_time;
	unsigned int x_bytes = 32 / 8 ;    //计算一行几个字节                            //字体x轴点的个数
	//32*32/8=128
	memcpy((char *)buff,&Str[Num * 128],128);  //32*32/8                              //把需要显示的字模数据提取到显示数组
	
	/* 显示字符 */
	for(y = 0; y < 32; y++)                                      //遍历显示字符的Y轴
	{//y = 0 x_time = 0 1 2 3
		for(x_time = 0; x_time < x_bytes; x_time++)              //x轴方向的字节数，8个像素点为1个字节
		{//LCD_Dis_32X32HZ(10,20)
			for(x = 0; x < 8; x++)                                 //每一个Y轴对应X轴有8个像素点
			{//buff[0*4+0] & 0x80 >>x
				/*  选择哪一行，哪一个字节 10 20 */ 
				if( buff[y * x_bytes + x_time] & (0x80 >> x) )    //判断需要显示的像素点是否为显示的字体像素点
				{		//10+1+8*0,	20
					LCD_Draw_Point(Xpos + x + 8 * x_time,Ypos + y,Pcolor);   //使用字体颜色显示像素点  
				}
				else
				{
				
					/* 图片混显时，不需要刷背景的底色 */
				}
			}
		}
	}
}




/*********************************************************************************
功  能： LCD画线函数 
说  明：在LCD液晶屏画出一条指定长度的线
参  数：*x1,y1:起点坐标
		*x2,y2:终点坐标 
		*pcolor：画笔颜色
返回值：无
**********************************************************************************/
void LCD_DrawLine(u16 x1, u16 y1, u16 x2, u16 y2, u16 pcolor)
{
	u16 i; 
	int xerr = 0,yerr = 0;
	int delta_x,delta_y,distance;  //delta_x、delta_y坐标增量变量
	int incx,incy;                 //方向标志位
	int uRow,uCol; 
	delta_x = x2-x1;                //计算坐标增量(计算终点和起点之间的距离) 
	delta_y = y2-y1; 
	uRow = x1; 
	uCol = y1; 
	if(delta_x > 0)           //设置单步方向，向下画线
		incx = 1;             
	else if(delta_x == 0)
		incx = 0;             //竖线 
	else 
	{
		incx = -1;            //设置单步方向，向上画线
		delta_x = -delta_x;   //数据取反
	} 
	if(delta_y > 0)           //设置单步方向，向前画线
		incy=1; 
	else if(delta_y == 0)
		incy=0;                //水平线 
	else
	{
		incy=-1;               //设置单步方向，向后画线
		delta_y = -delta_y;    //数据取反
	} 
	if( delta_x > delta_y)
		distance = delta_x;       //选取基本增量坐标轴(选取从哪一个点开始画) 
	else 
		distance = delta_y; 
	
	for(i = 0;i <= distance+1; i++ )      //画线输出 
	{  
		LCD_Draw_Point(uRow,uCol,pcolor);   //画点 
		xerr += delta_x ;                   //计算画点数               
		yerr += delta_y ; 
		if(xerr > distance)                 //x轴画一点结束
		{ 
			xerr -= distance; 
			uRow += incx;                     //控制方向
		} 
		if(yerr > distance) 
		{ 
			yerr -= distance; 
			uCol += incy; 
		} 
	}  
}  

/****************************************************************************************
功  能： LCD画矩形函数 
说  明： 在LCD液晶屏画出一个指定大小的矩形图案
参  数：*x1,y1:矩形起点坐标
		*x2,y2:矩形对角坐标 
		*pcolor：画笔颜色
返回值：无
**********************************************************************************/
void LCD_DrawRectangle(u16 x1, u16 y1, u16 x2, u16 y2,u16 pcolor)
{
	LCD_DrawLine(x1,y1,x2,y1,pcolor);
	LCD_DrawLine(x1,y1,x1,y2,pcolor);
	LCD_DrawLine(x1,y2,x2,y2,pcolor);
	LCD_DrawLine(x2,y1,x2,y2,pcolor);
}

/*********************************************************************************
功  能： LCD画圆函数 
说  明： 在LCD液晶屏画出一个指定大小的圆形图案
参  数：*x,y：圆心坐标
		*r：  圆的半径
		*pcolor：画笔颜色
返回值：无
**********************************************************************************/
void Draw_Circle(u16 x,u16 y,u8 r,u16 pcolor)
{
	int a,b;
	int di;
	a = 0;
	b = r;	  
	di = 3 - (r << 1);             //判断下个点位置的标志
	while(a <= b)
	{
		LCD_Draw_Point(x+a,y-b,pcolor);             //5
 		LCD_Draw_Point(x+b,y-a,pcolor);             //0           
		LCD_Draw_Point(x+b,y+a,pcolor);             //4               
		LCD_Draw_Point(x+a,y+b,pcolor);             //6 
		LCD_Draw_Point(x-a,y+b,pcolor);             //1       
 		LCD_Draw_Point(x-b,y+a,pcolor);             
		LCD_Draw_Point(x-a,y-b,pcolor);             //2             
  		LCD_Draw_Point(x-b,y-a,pcolor);             //7     	         
		a++;
		//使用Bresenham算法画圆     
		if(di<0)
		{
			di += 4 * a + 6;	
		}			
		else
		{
			di += 10 + 4 * (a-b);   
			b--;
		} 						    
	}
} 



/***********************************************************************************
功  能： LCD画十字函数 
说  明： 在LCD液晶屏画出一个长度为10的十字图形
参  数：*x.y：  点坐标  
		*color: 颜色
返回值：无
************************************************************************************/
void TP_draw_adjust_point(u16 x,u16 y,u16 color)
{
	u8 i;
	
	/* 设置十字的中心坐标 */
	LCD_Draw_Point(x,y,color);
	
	/* 十字长度大小为10 */
	for(i=1; i<10; i++)
	{
		LCD_Draw_Point(x-i,y,color);
		LCD_Draw_Point(x  ,y-i,color);
		LCD_Draw_Point(x+i,y,color);
		LCD_Draw_Point(x  ,y+i,color);
	}
}

/***************************************************************************************
功  能：LCD画（2*2大小）点函数 
说  明：在LCD液晶屏画出一个2X2大小的像素点
参  数：*x.y：  点坐标  
		*color: 颜色
返回值：无
****************************************************************************************/
void Draw_Big_Point(u16 x,u16 y,u16 color)
{	    
	LCD_Draw_Point(x,y,color);
	LCD_Draw_Point(x+1,y,color);
	LCD_Draw_Point(x,y+1,color);
	LCD_Draw_Point(x+1,y+1,color);	 	  	
}

/***********************************************************************************
功  能： LCD缩放显示字符函数 
说  明：在LCD液晶屏放大显示一个以8X16大小为基础的字符
参  数：Xpos：X坐标
		Ypos：Y坐标
		Str： 需要显示的字符
		Pcolor：字体颜色
		Bcolor：背景颜色
		size: 缩放倍数
返回值：无
************************************************************************************/
void LCD_Dis_Ascill_Sf(u16 Xpos, u16 Ypos, char Str, u16 Pcolor, u16 Bcolor, u16 Size)
{
	u8 buff[16];                                  //存放需要显示的字符字模
	u8 x,y;
	
	Str = Str - 32;                                //得到Ascill码值的偏移量
	memcpy((char *)buff,&ascill[Str * 16], 16);    //把需要显示的字模数据提取到显示数组 
	
	/* 设置字符的区域坐标 */	
	LCD_SetDrawBlock(Xpos,(Xpos + 8 * Size - 1),Ypos,(Ypos + 16 * Size - 1));
	
	/* 发送设置颜色命令*/
	LCD_ILI9341_CMD(0x2c);
	
	/* 显示字符 */
	for(y = 0; y < 16 * Size; y++)                 //循环写入字符的元素， 行列乘上放大倍数
	{
		for(x = 0; x < (8 * Size); x++)
		{
			if( buff[y / Size] & (0x80 >> x / Size) )
			{  
				LCD_ILI9341_Parameter(Pcolor);                //显示字体颜色
			}
			else
			{
				LCD_ILI9341_Parameter(Bcolor);                //显示背景颜色
			}
		}
	}
}

/***************************************************************************************************
功  能： LCD缩放显示字符串函数 
说  明： 在LCD液晶屏放大显示一个以8X16大小为基础的字符串
参  数：Xpos：X坐标
		Ypos：Y坐标
		*Str： ASCII字符串
		Pcolor：字体颜色
		Bcolor：背景颜色
		Size: 缩放倍数
返回值：无
**************************************************************************************************/
void LCD_Dis_Str_Sf(u16 Xpos, u16 Ypos, const unsigned char *Str, u16 Pcolor, u16 Bcolor, u16 Size)
{
	u8 i = 0;
	
	while(Str[i] != '\0' )
	{
		LCD_Dis_Ascill_Sf(Xpos + (i * (8 * Size)), Ypos, Str[i], Pcolor, Bcolor, Size);
		i++;
	}
}

/*********************************************************************************************
功  能： LCD缩放显示汉字函数 
说  明： 在LCD液晶屏放大显示一个以16X16大小为基础的汉字
参  数：Xpos：X坐标
		Ypos：Y坐标
		*Str： 需要显示的内容
		Pcolor：字体颜色
		Bcolor：背景颜色
		Size: 缩放倍数
返回值：无
************************************************************************************************/
void LCD_Dis_Hz_Sf(u16 Xpos, u16 Ypos, const unsigned char *Str, u16 Pcolor, u16 Bcolor, u16 Size)
{
	u8 buff[32];                        //存放需要显示的字符字模
	u32 x,y;
	u16 tmp;
	
	memcpy((char *)buff,Str, 32);       //把需要显示的字模数据提取到显示数组 
	
	/* 设置汉字的区域坐标 */	
	LCD_SetDrawBlock(Xpos,Xpos+16*Size-1,Ypos,Ypos+16*Size-1);
	
	/* 发送设置颜色命令*/
	LCD_ILI9341_CMD(0x2c);
	
	for(y = 0; y < 16*Size; y++)        //循环写入字符的元素
	{
		tmp = ((u16)buff[(y/Size)*2] << 8) | buff[(y/Size)*2+1]; // 合并两个子模
		
		for(x = 0; x < 16*Size; x++)
		{
			if(tmp & (0x8000 >> x/Size))
			{
				LCD_ILI9341_Parameter(Pcolor);                   //显示字体颜色
			}
			else
			{
				LCD_ILI9341_Parameter(Bcolor);                    //显示背景颜色
			}
		}
	}
}

/***********************************************************************************************
功  能：在LCD液晶屏放大混合显示一个以16X16大小为基础的汉字或者以8X16大小为基础的字符
参  数：Xpos：X坐标
		Ypos：Y坐标
		*Str： 需要显示的内容
		Pcolor：字体颜色
		Bcolor：背景颜色
		Size: 缩放倍数
返回值：无
备注:显示没有取模的汉字，汉字是显示不出来的，添加新汉字的方法：
1、取模16x16汉字(阴码、逐行、高位在前)
2、将取模好的好的数据粘贴到dzk.h文件的DZK[]数组最后
3、在Hz_Index[]数组后面加上取模数据的对应汉字
4、更改dzk.h文件中GB16_NUM宏定义的数值，这个宏的值就是Hz_Index[]中总的汉字个数
LCD_Dis_String(20,30,"济南mjkcfvbdk"....)
************************************************************************************************/
void LCD_Dis_String(u16 Xpos,u16 Ypos, const unsigned char *Str, u16 Pcolor, u16 Bcolor, u16 Size)
{
	u32 i;

	while (*Str != '\0')
	{
		if(*Str >= ' ' && *Str <= '~')                 //ascii字符
		{
			if( Xpos > (239 - (8 * Size)) )            //判断是否到一行的尽头
			{
				Xpos = 0;                              //X轴重新开始
				Ypos += 16 * Size;                     //Y轴换行
			}
			/* 显示一个字符 */
			LCD_Dis_Ascill_Sf(Xpos, Ypos, *Str, Pcolor, Bcolor, Size);    
			Xpos += 8 * Size;                         //X轴递增偏移一个字符的位置
			Str++;                                    //显示内容递增  
		}
		//"jkhgc比较好比较困难"
		else if(*Str >= 0xA1 && *Str <= 0xFE)         //汉字
		{
			if(Xpos > (319 - (16 * Size)))            //判断是否到一行的尽头
			{
				Xpos = 0;                             //X轴重新开始
				Ypos += 16 * Size;                    //Y轴换行
			}
			/* 汉字显示   buff [2]  --- */
			for (i = 0; i < GB16_NUM; i++)            //循环查找汉字列表中的所有汉字
			{//gon工rftgyhj   0XF2 ==
				if ( (*Str == Hz_Index[i*2]) && (*(Str+1) == Hz_Index[i*2+1]) )     //找到汉字的字模位置
				{
					LCD_Dis_Hz_Sf(Xpos, Ypos, &DZK[32*(i)], Pcolor, Bcolor, Size);  //显示一个汉字
					break;
				}
			}
			Xpos += 16 * Size;                          //X轴递增偏移一个汉字的位置
			Str += 2;                                   //显示内容递增，一个汉字占2个字节
		}
		else
		{
			break;
		}
	}
}



