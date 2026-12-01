#include "jq8900.h"

/*
RX---PD2
TX---PC12
全双工串口通信
*/
void JQ8900_UART5_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};//定义一个结构体变量
	USART_InitTypeDef UART_InitStruct = {0};
//	NVIC_InitTypeDef NVIC_InitStruct = {0};
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC|RCC_APB2Periph_GPIOD, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART5, ENABLE);
	
	//PA9----推挽输出---复用
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12 ;//12号GPIO口
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;//复用推挽输出
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;//输出速率是50Mhz
	GPIO_Init(GPIOC ,&GPIO_InitStruct);
	
	//PA10----浮空输入
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2 ;//2号GPIO口
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;//浮空输入
	GPIO_Init(GPIOD ,&GPIO_InitStruct);
	
	UART_InitStruct.USART_BaudRate = 9600;//设置波特率
	UART_InitStruct.USART_WordLength = USART_WordLength_8b;//设置传输的数据位数
	UART_InitStruct.USART_StopBits = USART_StopBits_1;//1个停止位
	UART_InitStruct.USART_Parity = USART_Parity_No ;//无校验
	UART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;//设置接受和发送使能
	UART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None; //硬件流失能
	USART_Init(UART5, &UART_InitStruct);
	
	//中断
//	USART_ITConfig(UART5, USART_IT_RXNE,ENABLE);//开启接收中断
//	
//	//配置中断优先级及中断源
//	NVIC_InitStruct.NVIC_IRQChannel = UART5_IRQn; 
//	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0; 
//	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0; 
//	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
//	NVIC_Init(&NVIC_InitStruct); 
	
	USART_Cmd(UART5, ENABLE);//使能串口
}

/*发送函数
buff为发送的内容
len为发送内容的长度
*/
void JQ8900_UART5_SendData(u8 *buff, u8 len)
{
	u8 i = 0;
	u16 sum = 0; // 校验和
	
	for(i = 0; i < len; i++)
	{
		sum += buff[i];
        USART_SendData(UART5, buff[i]);
		while(USART_GetFlagStatus(UART5, USART_FLAG_TXE) == RESET);
	}
	
	USART_SendData(UART5, sum & 0xFF);
	while(USART_GetFlagStatus(UART5, USART_FLAG_TXE) == RESET);
}

/*
播放语音函数
*/
void JQ8900_PlayFile(u8 file_id)
{
	u8 cmd[] = {0xAA, 0x07, 0x02, (file_id>>8) & 0xFF, file_id & 0xFF};
	JQ8900_UART5_SendData(cmd, sizeof(cmd));
}

/*
音量调节
*/
void JQ8900_SetVolume(u8 vol)
{
	u8 cmd[] = {0xAA, 0x13, 0x01, vol};
	JQ8900_UART5_SendData(cmd, sizeof(cmd));
}

//循环播放
void JQ8900_SetPlayMode(void)
{
    u8 cmd[] = {0xAA, 0x18, 0x01, 0x01}; //单曲循环
    JQ8900_UART5_SendData(cmd, sizeof(cmd));
}



