#include "usart.h"
#include "stdio.h"
#include "w25qxx.h"


/*
硬件连接：
USART_TX --- PA9  --- 推挽复用输出
USART_RX --- PA10 --- 浮空输入或带上拉输入
*/
/******************** USART模块初始化函数 *************************
Pclk：USART模块挂载总线时钟
Boand：USART模块所使用的波特率
*******************************************************************/
void USART1_Init(u32 Bount)
{
	float USARTDIV;
	unsigned int Mantissa;
	unsigned int Fraction;
	
	/* 设置USART模块功能管脚对应的GPIO端口 */
	/* 使用GPIO端口时钟 */
	RCC->APB2ENR |= 1 << 2;             //使能GPIOA时钟
	/* 设置GPIO端口工作模式 */
	GPIOA->CRH &= 0xfffff00f;
	GPIOA->CRH |= 0x000004b0;
	
	/* 配置USART模块工作模式 */
	RCC->APB2ENR |= 1 << 14;     //使能USART_1模块时钟
	USART1->CR1 &= ~(1 << 12);   //设置USART模块数据长度
	USART1->CR2 &= ~(3 << 12);   //1位停止位长度
	USART1->CR1 &= ~(1 << 10);   //禁止校验 
	USART1->CR1 |= 1 << 3;       //使能USART模块发送
	USART1->CR1 |= 1 << 2;       //使能USART模块接收
	
	/* 配置USART模块使用波特率 */
	USARTDIV = (float)((72 * 1000000) / (Bount * 16.0));
	Mantissa = (unsigned int)USARTDIV;
	Fraction = (USARTDIV - Mantissa + 0.5) * 16;
	USART1->BRR = (Mantissa << 4) | Fraction;
	
	/* 设置USART模块中断 */
	USART1->CR1 |= 1 << 5;       //使能接收中断
	NVIC_SetPriority(USART1_IRQn,NVIC_EncodePriority(7-2,1,1));
	NVIC_EnableIRQ(USART1_IRQn);
	
	USART_DMACmd(USART1,USART_DMAReq_Tx,ENABLE); //使能串口的DMA请求
	/* 使能USART模块 */
	USART1->CR1 |= 1 << 13;      //使能USART_1模块 
}


u8  font_wtite_start = 0;               //开始接收串口数据标志
u32 rec_num = 0;    //字库存储地址
u8 rec_sta = 0;  //接收完毕标志 rec_sta=1，接收完毕
/********************** 串口中断服务函数 ************************************/
void USART1_IRQHandler(void)
{
	char temp= 0;
	if(USART_GetITStatus(USART1,USART_IT_RXNE) && rec_sta == 0)
	{
		USART_ClearITPendingBit(USART1,USART_IT_RXNE);   //清标志
		font_wtite_start =1;  //开始接收标志
		TIM_Cmd(TIM2,DISABLE);  //关闭模块
		TIM2->CNT = 0;                            //计数器清零
		temp = USART1->DR;                         //读取接收到的数据
		W25QXX_Page_Write(rec_num++,&temp,1);      //把接收到的数据保存到W25Q64
		TIM2->CR1 |= 1 << 0;                      //启动定时器
	}
}

/***************** 串口发送字符串函数 **************************/
void USART_1_Send_Str(u8 *Data)
{
	while( *Data != '\0')
	{
		USART_SendData(USART1,*Data);
		while( !USART_GetFlagStatus(USART1,USART_FLAG_TC));       //发送完成
		Data++;
	}
}


/**********************printf底层函数**********************************/
int fputc(int data,FILE * file)
{
	while( !USART_GetFlagStatus(USART1,USART_FLAG_TC))
	{
		//轮询是否发送完成
	}
	USART_SendData(USART1,data);
	return data;
}


