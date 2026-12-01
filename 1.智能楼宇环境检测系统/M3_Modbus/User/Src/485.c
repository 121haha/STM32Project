#include "485.h"
#include "modbus.h"
#include "time.h"


/*
硬件连接：
USART3_TX --- PB10  --- 推挽复用输出
USART3_RX --- PB11 --- 浮空输入或带上拉输入
485_EN --- PA12 --- 通用推挽输出
*/
/******************** USART模块初始化函数 *************************
Pclk：USART模块挂载总线时钟
Boand：USART模块所使用的波特率
*******************************************************************/
void USART3_485_Init(u32 Bount)
{
	NVIC_InitTypeDef NVIC_InitStruct;
	GPIO_InitTypeDef GPIO_InitStruct;
	USART_InitTypeDef USART_InitStruct;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |RCC_APB2Periph_GPIOB,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);
	
	//PB10----复用推挽输出
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;  //推挽复用输出
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	//PB11----浮空输入
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;  //浮空输入
	GPIO_Init(GPIOB,&GPIO_InitStruct);	
	
	//PA12----推挽输出
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;  //推挽输出
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	//USART设置
	USART_InitStruct.USART_BaudRate = Bount;  //波特率
	USART_InitStruct.USART_WordLength = USART_WordLength_8b;  //数据位8位
	USART_InitStruct.USART_StopBits = USART_StopBits_1;
	USART_InitStruct.USART_Parity = USART_Parity_No;
	USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStruct.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
	USART_Init(USART3,&USART_InitStruct);
	
	NVIC_InitStruct.NVIC_IRQChannel = USART3_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStruct);
	
	USART_ITConfig(USART3,USART_IT_RXNE,ENABLE);
	USART_Cmd(USART3,ENABLE);  //使能串口
	
	RS485_REC_MOD();   //配置为接收模式  总处于接收状态
}


/*********************USART3中断服务函数*****************************************************/
void USART3_IRQHandler(void)
{
	u8 data = 0;
	if(USART3->SR & 1<<5)   //判断是否是接收中断
	{
		USART3->SR &= ~(1<<5);   //清标志位
		data = USART3->DR;
		printf("M3接收到的数据为：%x\r\n",data);
		TIM_Cmd(TIM2,DISABLE);
		TIM2->CNT = 0;
		modbus.recBuff[modbus.reccount++] = data;
		modbus.recTime = 0;   //超时接收
		TIM_Cmd(TIM2,ENABLE);                 //开启定时器
	}
}



/************************************************
函数功能  ：串口2的发送字符串函数
函数参数  ：
data ：要发送的数据
函数返回值：无
***************************************************/
void uart3_String(u8 * data,u32 len)
{
	RS485_SEND_MOD();   //发送模式
	while(len--)
	{
		USART3->DR = *data;   
		
		while(!(USART3->SR & 1 << 6))
		{
		     //检测发送完成标志位是否置1，如果没有置1就等待
		}
		data++;   
	}
	RS485_REC_MOD();   //接收模式
}


/***********************发送字节函数**************************************/
void RS485_Send_Byte(u8 data)
{
	while(!USART_GetFlagStatus(USART3,USART_FLAG_TC));//发送数据寄存器是否为空
	USART_SendData(USART3,data);//发送数据
	while(!USART_GetFlagStatus(USART3,USART_FLAG_TC));
}



