#include "ILI9341.h"
#include "time.h"
#include "stdio.h"


/*****************************************************************
LCD显示屏硬件管脚对应关系：
FSMC数据线（FSMC_D[15:0]）：
D0-D1   --- PD14-15---通用推挽输出
D2-D3   --- PD0-PD1---通用推挽输出
D4-D12  --- PE7-PE15---通用推挽输出
D13-D15 --- PD8-PD10---通用推挽输出
CS ------ PG12---通用推挽输出
RS/DC ------ PF12---通用推挽输出
WR ------ PD5---通用推挽输出
RD ------ PD4---通用推挽输出
LCD控制线：
BL -- PB15---通用推挽输出
*******************************************************************/
void LCD_Poin_Init(void)
{

	/* 使能LCD硬件管脚时钟 */
	RCC->AHB1ENR |= (1<<3);//开PD
	RCC->AHB1ENR |= (1<<4);//开PE
	RCC->AHB1ENR |= (1<<6);//开PG
	RCC->AHB1ENR |= (1<<1);//开PB
	RCC->AHB1ENR |= (1<<5);//开PF
	
	
	/* 设置LCD硬件管脚模式 */
	/* DB0~DB15数据线：推挽输出  时钟50M */
	/*  1<<28   10000000000000000000000000000
	GPIOD->MODER |=(1<<(2*4));
	GPIOD->MODER |=(1<<(2*15));
	GPIOD->MODER = 0x0505001;	
	*/
	GPIOD->MODER |=(0X1<<(2*14))|(0X1<<(2*15));   //配置成通用输出  
	GPIOD->OSPEEDR |=(0X2<<(2*14))|(0X2ul<<(2*15)); //配置成输出速率50M 		
	
	
	GPIOD->MODER |=(0X1<<(2*0))|(0X1<<(2*1));     //配置成通用输出  
	GPIOD->OSPEEDR |=(0X2<<(2*0))|(0X2<<(2*1));   //配置成输出速率50M
	//
	GPIOE->MODER |= 0x55554000;                    //配置成通用输出  
	GPIOE->OSPEEDR |=0x55554000;                  //配置成输出速率50M

	GPIOD->MODER |=(0X1<<(2*8))|(0X1<<(2*9))|(0X1<<(2*10));  //配置成通用输出  
	GPIOD->OSPEEDR |=(0X2<<(2*1))|(0X2<<(2*1))|(0X2<<(2*1));   //配置成输出速率50M
	
	/* 控制线：推挽输出  时钟50M 空闲为高电平 */
	GPIOD->MODER |=(0X1<<(2*4))|(0X1<<(2*5));  //配置成通用输出  
	GPIOD->OSPEEDR |=(0X2<<(2*4))|(0X2<<(2*5));
	GPIOD->ODR |= (1<<4)|(1<<5);
	
	GPIOG->MODER |=(0X1<<(2*12));              //配置成通用输出  
	GPIOG->OSPEEDR |=(0X2<<(2*12));
	GPIOG->ODR |= (1<<12);

	GPIOF->MODER |=(0X1<<(2*12));              //配置成通用输出  
	GPIOF->OSPEEDR |=(0X2<<(2*12));
	GPIOF->ODR |= (1<<12);
	
	GPIOB->MODER |=(0X1<<(2*15));               //配置成通用输出  
	GPIOB->OSPEEDR |=(0X2ul<<(2*15));
	GPIOB->ODR &= ~(1<<15);                     //关闭背光，在LCD初始化完后再打开	

}


/**************************************************************
函数功能：写命令函数
参数：	命令
返回值：无
***************************************************************/
void LCD_ILI9341_CMD(u16 cmmon)
{	
	GPIOG->ODR &= ~(1<<12);		//拉低片选
	GPIOF->ODR &= ~(1<<12);		//数据/命令选择管脚拉低
	GPIOD->ODR &= ~(1<<5);		//写使能（拉低有效）
	//0001 0000
	if(cmmon & 0x01)   GPIOD->ODR |= 1<<14;  else GPIOD->ODR &= ~(1<<14);
	if(cmmon & 0x02)   GPIOD->ODR |= 1<<15;	 else GPIOD->ODR &= ~(1<<15);
	if(cmmon & 0x04)   GPIOD->ODR |= 1<<0;	 else GPIOD->ODR &= ~(1<<0);
	if(cmmon & 0x08)   GPIOD->ODR |= 1<<1;	 else GPIOD->ODR &= ~(1<<1);
	if(cmmon & 0x10)   GPIOE->ODR |= 1<<7;	 else GPIOE->ODR &= ~(1<<7);
	if(cmmon & 0x20)   GPIOE->ODR |= 1<<8;	 else GPIOE->ODR &= ~(1<<8);
	if(cmmon & 0x40)   GPIOE->ODR |= 1<<9;	 else GPIOE->ODR &= ~(1<<9);
	if(cmmon & 0x80)   GPIOE->ODR |= 1<<10;	 else GPIOE->ODR &= ~(1<<10);
	if(cmmon & 0x0100) GPIOE->ODR |= 1<<11;	 else GPIOE->ODR &= ~(1<<11);
	if(cmmon & 0x0200) GPIOE->ODR |= 1<<12;	 else GPIOE->ODR &= ~(1<<12);
	if(cmmon & 0x0400) GPIOE->ODR |= 1<<13;	 else GPIOE->ODR &= ~(1<<13);
	if(cmmon & 0x0800) GPIOE->ODR |= 1<<14;	 else GPIOE->ODR &= ~(1<<14);
	if(cmmon & 0x1000) GPIOE->ODR |= 1<<15;	 else GPIOE->ODR &= ~(1<<15);
	if(cmmon & 0x2000) GPIOD->ODR |= 1<<8;	 else GPIOD->ODR &= ~(1<<8);
	if(cmmon & 0x4000) GPIOD->ODR |= 1<<9;	 else GPIOD->ODR &= ~(1<<9);
	if(cmmon & 0x8000) GPIOD->ODR |= 1<<10;	 else GPIOD->ODR &= ~(1<<10);

	GPIOD->ODR |= 1<<5;			//拉高写使能（结束）
	GPIOG->ODR |= 1<<12;		//拉高片选
}

/**************************************************************
函数功能：写数据函数
参数：	数据
返回值：无
***************************************************************/
void LCD_ILI9341_Parameter(u16 data)
{
	GPIOG->ODR &= ~(1<<12);		//拉低片选
	GPIOF->ODR |= 1<<12;		//数据/命令选择管脚拉高
	GPIOD->ODR &= ~(1<<5);		//写使能（拉低有效）
	if(data & 0x01)   GPIOD->ODR |= 1<<14;   else GPIOD->ODR &= ~(1<<14);
	if(data & 0x02)   GPIOD->ODR |= 1<<15;	 else GPIOD->ODR &= ~(1<<15);
	if(data & 0x04)   GPIOD->ODR |= 1<<0;	 else GPIOD->ODR &= ~(1<<0);
	if(data & 0x08)   GPIOD->ODR |= 1<<1;	 else GPIOD->ODR &= ~(1<<1);
	if(data & 0x10)   GPIOE->ODR |= 1<<7;	 else GPIOE->ODR &= ~(1<<7);
	if(data & 0x20)   GPIOE->ODR |= 1<<8;	 else GPIOE->ODR &= ~(1<<8);
	if(data & 0x40)   GPIOE->ODR |= 1<<9;	 else GPIOE->ODR &= ~(1<<9);
	if(data & 0x80)   GPIOE->ODR |= 1<<10;	 else GPIOE->ODR &= ~(1<<10);
	if(data & 0x0100) GPIOE->ODR |= 1<<11;	 else GPIOE->ODR &= ~(1<<11);
	if(data & 0x0200) GPIOE->ODR |= 1<<12;	 else GPIOE->ODR &= ~(1<<12);
	if(data & 0x0400) GPIOE->ODR |= 1<<13;	 else GPIOE->ODR &= ~(1<<13);
	if(data & 0x0800) GPIOE->ODR |= 1<<14;	 else GPIOE->ODR &= ~(1<<14);
	if(data & 0x1000) GPIOE->ODR |= 1<<15;	 else GPIOE->ODR &= ~(1<<15);
	if(data & 0x2000) GPIOD->ODR |= 1<<8;	 else GPIOD->ODR &= ~(1<<8);
	if(data & 0x4000) GPIOD->ODR |= 1<<9;	 else GPIOD->ODR &= ~(1<<9);
	if(data & 0x8000) GPIOD->ODR |= 1<<10;	 else GPIOD->ODR &= ~(1<<10);
	GPIOD->ODR |= 1<<5;			//拉高写使能（结束）
	GPIOG->ODR |= 1<<12;		//拉高片选
}



/**************************ILI9341初始化代码**************************************/
void LCD_Init(void)
{
	u32 id;
	LCD_Poin_Init();

	/************LCD驱动代码*****************************/
	
	LCD_ILI9341_CMD(0xCF);
	LCD_ILI9341_Parameter (0x00);
	LCD_ILI9341_Parameter (0x83);
	LCD_ILI9341_Parameter (0X30);
	LCD_ILI9341_CMD(0xED);
	LCD_ILI9341_Parameter (0x64);
	LCD_ILI9341_Parameter (0x03);
	LCD_ILI9341_Parameter (0X12);
	LCD_ILI9341_Parameter (0X81);
	LCD_ILI9341_CMD(0xE8);
	LCD_ILI9341_Parameter (0x85);
	LCD_ILI9341_Parameter (0x01);
	LCD_ILI9341_Parameter (0x79);
	LCD_ILI9341_CMD(0xCB);
	LCD_ILI9341_Parameter (0x39);
	LCD_ILI9341_Parameter (0x2C);
	LCD_ILI9341_Parameter (0x00);
	LCD_ILI9341_Parameter (0x34);
	LCD_ILI9341_Parameter (0x02);
	LCD_ILI9341_CMD(0xF7);
	LCD_ILI9341_Parameter (0x20);

	LCD_ILI9341_CMD(0xEA);
	LCD_ILI9341_Parameter (0x00);
	LCD_ILI9341_Parameter (0x00);
	LCD_ILI9341_CMD(0xC0);																		  //Power control
	LCD_ILI9341_Parameter (0x1D); 																	//VRH[5:0]
	LCD_ILI9341_CMD(0xC1); 																		//Power control
	LCD_ILI9341_Parameter (0x11); 																	//SAP[2:0];BT[3:0]
	LCD_ILI9341_CMD(0xC5); 																		//VCM control
	LCD_ILI9341_Parameter (0x33);
	LCD_ILI9341_Parameter (0x34);
	LCD_ILI9341_CMD(0xC7); 																		//VCM control2
	LCD_ILI9341_Parameter (0Xbe);
	LCD_ILI9341_CMD(0x36); 																		// Memory Access Control
	LCD_ILI9341_Parameter (0x08);
	LCD_ILI9341_CMD(0xB1);
	LCD_ILI9341_Parameter (0x00);
	LCD_ILI9341_Parameter (0x1B);
	LCD_ILI9341_CMD(0xB6); 																		// Display Function Control
	LCD_ILI9341_Parameter (0x0A);
	LCD_ILI9341_Parameter (0xA2);
	LCD_ILI9341_CMD(0xF2);																		 	// 3Gamma Function Disable
	LCD_ILI9341_Parameter (0x00);
	LCD_ILI9341_CMD(0x26); 																		//Gamma curve selected
	LCD_ILI9341_Parameter (0x01);
	LCD_ILI9341_CMD(0xE0); 																		//Set Gamma
	LCD_ILI9341_Parameter (0x0F);
	LCD_ILI9341_Parameter (0x23);
	LCD_ILI9341_Parameter (0x1F);

	LCD_ILI9341_Parameter (0x09);
	LCD_ILI9341_Parameter (0x0f);
	LCD_ILI9341_Parameter (0x08);
	LCD_ILI9341_Parameter (0x4B);
	LCD_ILI9341_Parameter (0Xf2);
	LCD_ILI9341_Parameter (0x38);
	LCD_ILI9341_Parameter (0x09);
	LCD_ILI9341_Parameter (0x13);
	LCD_ILI9341_Parameter (0x03);
	LCD_ILI9341_Parameter (0x12);
	LCD_ILI9341_Parameter (0x07);
	LCD_ILI9341_Parameter (0x04);
	LCD_ILI9341_CMD(0XE1); 																		//Set Gamma
	LCD_ILI9341_Parameter (0x00);
	LCD_ILI9341_Parameter (0x1d);
	LCD_ILI9341_Parameter (0x20);
	LCD_ILI9341_Parameter (0x02);
	LCD_ILI9341_Parameter (0x11);
	LCD_ILI9341_Parameter (0x07);
	LCD_ILI9341_Parameter (0x34);
	LCD_ILI9341_Parameter (0x81);
	LCD_ILI9341_Parameter (0x46);
	LCD_ILI9341_Parameter (0x06);
	LCD_ILI9341_Parameter (0x0e);
	LCD_ILI9341_Parameter (0x0c);
	LCD_ILI9341_Parameter (0x32);
	LCD_ILI9341_Parameter (0x38);
	LCD_ILI9341_Parameter (0x0F);
	
	LCD_ILI9341_CMD(0x11); 																				// Sleep out
	Time6_ms(120);
	LCD_ILI9341_CMD(0x29); 		

	
	/*以下由用户自行添加（按实际编写）*/
	LCD_ILI9341_CMD(0x3a);   		//发送命令设置颜色位深
	LCD_ILI9341_Parameter(0x55);	//设置颜色位深为16BPP
	LCD_ILI9341_CMD(0x36);   		//设置命令LCD扫描方向
	LCD_ILI9341_Parameter(0x08);	//从左到右从上到下-----
	LCD_Clear(0,240,0,320,RGB(255,255,255));	//清屏成白色

	GPIOB->ODR |= 1<<15;                     //开启背光	
}

/*************************************************************************************
函数功能：RGB颜色转换函数
函数说明：把指定的8-8-8颜色码转换成5-6-5颜色码
函数形参：  R  G    B: 红绿蓝 24BPP（8-8-8）格式颜色码
函数返回值：16BPP的颜色码
*************************************************************************************/
u16 RGB(u8 R,u8 G,u8 B)
{
	u16 color;//1100 1 0001 11 1000 0
	color = ((R>>3)<<11)|((G>>2)<<5)|(B>>3);
	return color;
}
/*************************** ******************************
函数功能：LCD清屏函数
参数：
	SX,EX:X轴的起始坐标和结束坐标
	SY,EY：Y轴的起始坐标和结束坐标
	color：设置的颜色
**********************************************************/
void LCD_Clear(u16 SX,u16 EX,u16 SY,u16 EY , u16 color )
{//1110 1101  1101 0010
	u32 i;
	LCD_ILI9341_CMD(0X2A);					//发送命令，设置X轴坐标
	LCD_ILI9341_Parameter(SX>>8);	//发送起始坐标的高8位
	LCD_ILI9341_Parameter(SX);		//发送起始坐标的低8位
	LCD_ILI9341_Parameter(EX>>8);	//发送结束坐标的高8位
	LCD_ILI9341_Parameter(EX);		//发送结束坐标的低8位
	//1001 1101 1010 0101
	LCD_ILI9341_CMD(0X2B);					//发送命令，设置Y轴坐标
	LCD_ILI9341_Parameter((SY&0XFF00)>>8);	//发送起始坐标的高8位
	LCD_ILI9341_Parameter((SY&0X00FF));		//发送起始坐标的低8位
	LCD_ILI9341_Parameter((EY&0XFF00)>>8);	//发送结束坐标的高8位
	LCD_ILI9341_Parameter((EY&0X00FF));		//发送结束坐标的低8位

	LCD_ILI9341_CMD(0x2c);//设置颜色
	//I = 0; I <240*320  I++
	for(i=0;i<(EX-SX)*(EY-SY);i++)
	{//
		LCD_ILI9341_Parameter(color);		//输入清屏的颜色
	}
}






