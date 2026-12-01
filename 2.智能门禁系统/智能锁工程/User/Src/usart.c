#include "usart.h"


/*
硬件连接：
USART_TX --- PA9  --- 推挽复用输出
USART_RX --- PA10 --- 浮空输入或带上拉输入
*/
/******************** USART模块初始化函数 *************************
Pclk：USART模块挂载总线时钟
Boand：USART模块所使用的波特率
*******************************************************************/
void USART1_Init(u32 Baud)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};//定义一个结构体变量
	USART_InitTypeDef USART_InitStruct = {0};
	NVIC_InitTypeDef NVIC_InitStruct = {0};
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_USART1, ENABLE);
	
	//PA9----推挽输出---复用
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9 ;//9号GPIO口
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;//复用推挽输出
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;//输出速率是50Mhz
	GPIO_Init(GPIOA ,&GPIO_InitStruct);
	
	//PA10----浮空输入
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10 ;//1号GPIO口
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;//浮空输入
	GPIO_Init(GPIOA ,&GPIO_InitStruct);
	
	USART_InitStruct.USART_BaudRate = Baud;//设置波特率
	USART_InitStruct.USART_WordLength = USART_WordLength_8b;//设置传输的数据位数
	USART_InitStruct.USART_StopBits = USART_StopBits_1;//1个停止位
	USART_InitStruct.USART_Parity = USART_Parity_No ;//无校验
	USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;//设置接受和发送使能
	USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None; //硬件流失能
	USART_Init(USART1, &USART_InitStruct);	
	
	//中断
	USART_ITConfig(USART1, USART_IT_RXNE,ENABLE);//开启接收中断
	USART_ITConfig(USART1, USART_IT_IDLE,ENABLE);//新增：开启空闲中断！！
	USART_ClearITPendingBit(USART1, USART_IT_RXNE);
	//配置中断优先级及中断源
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//设置中断优先级分组
	NVIC_InitStruct.NVIC_IRQChannel = USART1_IRQn; 
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0; 
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0; 
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStruct); 
	
	
	USART_Cmd(USART1, ENABLE);//使能串口
}

u8 usart1_buff[256] = {0};
u16  usart1_count = 0;
volatile u16 usart1_frame_len = 0;
u8   usart1_flag  = 0;
void USART1_IRQHandler(void)
{
	u8 num = 0;
	if(USART_GetITStatus(USART1, USART_IT_RXNE) == 1)
	{
		USART_ClearFlag(USART1, USART_IT_RXNE); 
		num = USART_ReceiveData(USART1);
		if (usart1_count < sizeof(usart1_buff) - 1)
		{
			usart1_buff[usart1_count++] = num;
		}
	}

	if(USART_GetITStatus(USART1, USART_IT_IDLE) == 1)
	{
		USART_ClearITPendingBit(USART1, USART_IT_IDLE); //F1标准库函数直接清除IDLE标志
		usart1_buff[usart1_count] = '\0';  //字符串结束符
		usart1_frame_len = usart1_count;
		usart1_flag = 1;                   //标记接收完成
		num = USART_ReceiveData(USART1);   //清空数组
		usart1_count = 0; // 交给main处理完数据之后清零
	}
}


/**
 * @brief printf重定向，使用USART1输出
 */
//重定向
int fputc(int data,FILE *file)
{
	while(!(USART_GetFlagStatus(USART1,USART_FLAG_TC)))
	{
		;//轮询检测数据是否传输完成
	}
	USART_SendData(USART1, data);//发送数据
	return data;
}







