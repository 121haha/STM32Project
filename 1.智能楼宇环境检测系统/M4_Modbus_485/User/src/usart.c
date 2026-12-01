#include "usart.h" 
#include "stdio.h"

/*
硬件连接
USART_1_TXD --- PA9
USART_1_RXD --- PA10
*/
/******************** USART_1初始化函数 **********************
Boand：USART模块指定波特率值
Over8：串口模块波特率滤波值(0：16倍过采样，1：8倍过采样)
*************************************************************/
void USART_1_Init(u32 Boand)
{
	float USARTDIV = 0;           //波特率计算值
	u32 DIV_Mantissa = 0;         //波特率计算值整数部分
	u32 DIV_Fraction = 0;         //波特率计算值小数部分
	
	/* 设置USART模块对应的GPIO端口 */
	RCC->AHB1ENR |= 1 << 0;                      //使能GPIOA时钟
	/* USART_1_TXD(PA9) */
	GPIOA->MODER &= ~(3 << (9 * 2));             //清零
	GPIOA->MODER |= 2 << (9 * 2);                //复用功能
	GPIOA->AFR[1] &= ~(0x0f << ((9 - 8) * 4));   //清零
	GPIOA->AFR[1] |= 7 << ((9 - 8) * 4);         //复用对象为USART_1模块
	/* USART_1_RXD(PA10) */
	GPIOA->MODER &= ~(3 << (10 * 2));            //清零
	GPIOA->MODER |= 2 << (10 * 2);               //复用功能
	GPIOA->AFR[1] &= ~(0x0f << ((10 - 8) * 4));  //清零
	GPIOA->AFR[1] |= 7 << ((10 - 8) * 4);        //复用对象为USART_1模块
	
	/* 设置USART模块的工作方式 */
	RCC->APB2ENR |= 1 << 4;                      //使能USART_1模块时钟
	USART1->CR1 &= ~(1 << 12);                   //1位起始+8位数据+n位停止
	USART1->CR2 &= ~(3 << 12);                   //1位停止位
	USART1->CR1 &= ~(1 << 10);                   //禁止奇偶校验
	USART1->CR1 |= 1 << 3;                       //使能USART_1发送器
	USART1->CR1 |= 1 << 2;                       //使能USART_1接收器
	
	/* 设置USART模块的波特率 */
	USART1->CR1 &= ~(1 << 15);               //16倍过采样
	USARTDIV = (float)((84 * 1000000) / (8.0 * (2 - 0) * Boand));  //计算波特率计算值
	DIV_Mantissa = USARTDIV;                               //得到整数部分
	DIV_Fraction = (u32)((USARTDIV - DIV_Mantissa) * 16);  //得到小数部分
	USART1->BRR = (DIV_Mantissa << 4) | DIV_Fraction;      //把计算值写入波特率寄存器
	
	/* USART模块使能 */
	USART1->CR1 |= 1 << 13;                                //使能USART_1模块	
}


/******************** USART_1发送字符串函数 **********************
*Str：需要发送的字符串数据
*****************************************************************/
void USART_1_Send_Str(char *Str)
{
	while(*Str != '\0')       //发送字符串中的每一个字符
	{
		USART1->DR = *Str;    //把需要发送的字符写入数据寄存器
		while( !(USART1->SR & (1 << 7)) )
		{
			/* 等待发送完成 */
		}
		Str++;                //字符串地址偏移，指向下一个字符
	}
}


/******************** printf打印函数 *****************************
fputc函数是printf打印函数的底层输出函数
*****************************************************************/
int fputc(int data, FILE *file)
{
	USART1->DR = data;         //把需要打印的数据写入USART数据寄存器
	while( !(USART1->SR & (1 << 7)) )
	{
		/* 等待发送完成 */
	}
	return data;
}







