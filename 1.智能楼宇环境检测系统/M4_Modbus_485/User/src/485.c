#include "485.h"
#include "modbus.h"
#include "stdio.h"


/*
硬件连接：
USART_2_TXD --- PA2
USART_2_RXD --- PA3
PG8----485_RE -----推挽输出----1发送 0接收
*/
/******************** USART_2初始化函数 **********************
Boand：USART模块指定波特率值
Over8：串口模块波特率滤波值(0：16倍过采样，1：8倍过采样)
*************************************************************/
void USART2_485_Init(u32 Boand, u8 Over8)
{
	
	/* 设置USART模块对应的GPIO端口 */
	RCC->AHB1ENR |= 1 << 0;                      //使能GPIOA时钟
	RCC->AHB1ENR |= 1 << 6;                       //使能G口时钟
	/* USART_1_TXD(PA2) */
	GPIOA->MODER &= ~(3 << (2 * 2));             //清零
	GPIOA->MODER |= 2 << (2 * 2);                //复用功能
	GPIOA->AFR[0] &= ~(0x0f << (2 * 4));   //清零
	GPIOA->AFR[0] |= 7 << (2 * 4);         //复用对象为USART_1模块
	/* USART_1_RXD(PA3) */
	GPIOA->MODER &= ~(3 << (3 * 2));            //清零
	GPIOA->MODER |= 2 << (3* 2);               //复用功能
	GPIOA->AFR[0] &= ~(0x0f << (3 * 4));  //清零
	GPIOA->AFR[0] |= 7 << (3 * 4);        //复用对象为USART_1模块
	/*485_RE---PG8*/
	GPIOG->MODER &= ~(3 << (8 * 2));            //清零
	GPIOG->MODER |= 1 << (8 * 2);               //推挽输出
	/* 设置USART模块的工作方式 */
	RCC->APB1ENR |= 1 << 17;                      //使能USART_2模块时钟
	USART2->CR1 &= ~(1 << 12);                   //1位起始+8位数据+n位停止
	USART2->CR2 &= ~(3 << 12);                   //1位停止位
	USART2->CR1 &= ~(1 << 10);                   //禁止奇偶校验
	USART2->CR1 |= 1 << 3;                       //使能USART_2发送器
	USART2->CR1 |= 1 << 2;                       //使能USART_2接收器
	
	/* 设置USART模块的波特率 */
	if(Over8 != 0)
	{
		USART2->CR1 |= 1 << 15;                  //8倍过采样
	}
	else
	{
		USART2->CR1 &= ~(1 << 15);               //16倍过采样
	}
	
	USART2->BRR = 42000000 / Boand;
	
	USART2->CR1 |= 1 << 5;                    //接收中断使能

	NVIC_SetPriority(USART2_IRQn,NVIC_EncodePriority(7-2,1,1));
	NVIC_EnableIRQ(USART2_IRQn);	
	
	/* USART模块使能 */
	USART2->CR1 |= 1 << 13;                                //使能USART_2模块
	RS485_REC_MOD();     //配置为接收模式

}

/*********************USART2接收中断服务函数*****************************************************/
void USART2_IRQHandler(void)
{
	u8 data;
	if(USART2->SR & 1<<5)
	{
		USART2->SR &= ~(1<<5);   //清标志位
		data = USART2->DR;
		TIM7->CR1 &= ~(1<<0);  //关闭模块
		TIM7->CNT = 0;
		modbus.recBuff[modbus.reccount++] = data;
		modbus.recTime = 0;   //超时接收
		TIM7->CR1 |= 1<<0;  //开启模块
	}
}
/************************************************
函数功能  ：串口2的发送字符串函数
函数参数  ：
data  ： 要发送的数据
函数返回值：无
***************************************************/
void uart2_String(u8 * data,u32 len)
{
	RS485_SEND_MOD();   //发送模式
	while(len--)
	{
		USART2->DR = *data;   
		
		while(!(USART2->SR & 1 << 6))
		{
		     //检测发送完成标志位是否置1，如果没有置1就等待
		}
		data++;   
	}
	RS485_REC_MOD();   //接收模式
}


/**************************************************************************************************
函数功能：串口发送字符函数
函数形参：
data：需要发送的数据
函数返回值：无
***************************************************************************************************/
void RS485_Send(u8 data)
{
	while(!(USART2->SR & 1 << 6));        //等待上一位数据发送完成
	USART2->DR = data;                  //把需要发送的数据写入发送数据寄存器
	while(!(USART2->SR & 1 << 6));        //等待上一位数据发送完成
}





