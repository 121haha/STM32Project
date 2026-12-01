#include "iic.h"

/*
IIC初始化函数----将按键按下的值用IIC读取出来
IIC_SCL----PB6----
IIC_SDA----PB7----浮空输入   
*/

/*******************************************************************
函数功能 ：初始化SDA为浮空输入模式  
*******************************************************************/
void SDA_IN(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	//F1浮空输入：GPIO_Mode_IN_FLOATING
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_7;     
	GPIO_Init(GPIOB, &GPIO_InitStruct);
}

/*******************************************************************
函数功能 ：初始化SDA为通用推挽输出模式 
*******************************************************************/
void SDA_OUT(void)
{
	GPIO_InitTypeDef  GPIO_InitStruct;	
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;  //F1推挽输出
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_7;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStruct); 
	
}
/***********************************************************
函数功能：IIC引脚初始化 软件I2C 
硬件接口：
	IIC_SCL ---- PB6 -----通用推挽输出
	IIC_SDA ---- PB7 -----推挽输出 /浮空输入切换
************************************************************/
void IIC_Pin_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	//SCL PB8 推挽输出
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStruct); 
	
//	//初始SDA设为输出
//	SDA_OUT();
	
	//I2C空闲：SDA SCL拉高
	SDA_H();
	SCL_H();
}



/*******************************************************************
函数功能 ：起始信号
*******************************************************************/
void IIC_Start(void)
{
	SDA_OUT();//数据线切换成输出模式
	SDA_H();
	SCL_H();
	TIM3_us(5);
	SDA_L();
	TIM3_us(4);
	SCL_L();
}

/*******************************************************************
函数功能：结束信号
*******************************************************************/
void IIC_Stop(void)
{
    SDA_OUT();
    SCL_L();      
    SDA_L();      // 先把SDA拉低，确保后面能产生上升沿
    SCL_H();  
	TIM3_us(5);
    SDA_H();     
//    TIM3_us(5);  
//    SDA_L();
 
}

/**********************************************************************
函数功能：发送应答
**********************************************************************/
void IIC_Send_ACK(void)
{
	
	SCL_L();
	SDA_OUT();
	SDA_L();
	TIM3_us(5);
	SCL_H();
	TIM3_us(4);
	SCL_L();
}

/*******************************************************************
函数功能：发送非应答信号
*******************************************************************/
void IIC_Send_NoACK(void)
{
	
	SCL_L();
	SDA_OUT(); 
	SDA_H();
	TIM3_us(4);
	SCL_H();
	TIM3_us(4);
	SCL_L();
}

/*******************************************************************
函数功能 ：发送8位数据
函数参数：
dat：要发送的数据
*******************************************************************/
void IIC_Send_Data(u8 dat)
{
	u8 i;
	SDA_OUT();
	SCL_L();
	for(i = 0; i < 8; i++)
	{
		if(dat & 0x80)//判断要发送的数据的最高位是1还是0
			 //data：1010 0011
			 //0x80：1000 0000
		{
			SDA_H();     //写1
		}
		else
		{
			SDA_L();     //写0
		}
		dat <<= 1;//dat = dat<<1
		TIM3_us(5);
		SCL_H();
		TIM3_us(4);
		SCL_L();	
	}
}

/*******************************************************************
函数功能 ：等待应答---等待从机发送过来的应答和非应答
函数返回值：
	0：应答---接收到数据
	1：非应答
*******************************************************************/

u8 IIC_Get_ACK(void)
{
    u8 ack = 0;
    
    SCL_L();        // 1. 先拉低 SCL，准备切换 SDA
    SDA_IN();       // 2. 主机切换为输入模式，释放 SDA 线控制权
    TIM3_us(5);     // 留下时间给从机把 SDA 拉低 (t_su(DAT))
    
    SCL_H();        // 3. 拉高 SCL，进入采样阶段
    TIM3_us(5);     // 保持高电平稳定
    
    if(READ_SDA())  // 4. 高电平期间读取 SDA
    {
        ack = 1;    // 读到 1 代表 NACK (无应答)
    }
    else
    {
        ack = 0;    // 读到 0 代表 ACK (有应答)
    }
    
    SCL_L();        // 5. 拉低 SCL，完成第 9 个时钟脉冲
    return ack;
}

/*******************************************************************
函数功能 ：读取8位数据
函数参数：ack：0：非应答  1：应答
函数返回值：读取到的数据
*******************************************************************/
u8 IIC_Read_Data(u8 ack)
{
	unsigned char i,date = 0;
	SDA_IN();
	for(i = 0; i < 8; i++)
	{	
		SCL_L();
		TIM3_us(5);
		SCL_H();//0001 1010
		//0011 0100
		date <<= 1;//0011 0100
		//0110 1000
		if( READ_SDA() )//读到的1
		{
			date++;
			//		data: 0011 0100
			//		1	：0000 0001
			//======      0011 0101
			//+1
			
		}
		//data:0011 0100
		TIM3_us(4);
	}
	if(ack)
	{
		IIC_Send_ACK();   //发送应答
	}
	else
	{
		IIC_Send_NoACK();  //发送非应答
	}
	return date;

}




