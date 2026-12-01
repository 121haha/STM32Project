#include "wifi.h"

static const char SendData[9][80] = {
	"AT+CWMODE=3\r\n",                              //设置WIFI模式
	"AT+CWSAP=\"ESP8266\",\"88888888\",5,3\r\n",    //设置AP属性
	"AT+CIPAP=\"192.168.1.1\"\r\n",                 //设置IP地址
	"AT+CIPMUX=1\r\n",                                  //设置多连接
	"AT+CIPSERVER=1,32770\r\n",                            //建立TCP服务器
	"AT+CWJAP=\"xydxz\",\"88888888\"\r\n",          //连接到WIFI网络
	"AT+CIFSR\r\n",                                     //查询IP地址
	"AT+CIPSTART=0,\"TCP\",\"192.168.137.1\",8888\r\n", //建立TCP连接
};

void ESP8266_USART2_Init(u32 Baud)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	USART_InitTypeDef USART_InitStruct = {0};
	NVIC_InitTypeDef NVIC_InitStruct = {0};
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA ,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_3;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOA ,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_4;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA ,&GPIO_InitStruct);
	GPIO_SetBits(GPIOA, GPIO_Pin_4);
	
	USART_InitStruct.USART_BaudRate = Baud;
	USART_InitStruct.USART_WordLength = USART_WordLength_8b;
	USART_InitStruct.USART_StopBits = USART_StopBits_1;
	USART_InitStruct.USART_Parity = USART_Parity_No ;
	USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_Init(USART2, &USART_InitStruct);	
	
	USART_ITConfig(USART2, USART_IT_RXNE,ENABLE);
	USART_ITConfig(USART2, USART_IT_IDLE,ENABLE);
	USART_ClearITPendingBit(USART2, USART_IT_RXNE);

	NVIC_InitStruct.NVIC_IRQChannel = USART2_IRQn; 
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0; 
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0; 
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStruct); 
	
	USART_Cmd(USART2, ENABLE);
}

u8 usart2_buff[256] = {0};
u8 usart2_count = 0;
u8 usart2_flag  = 0;

void USART2_IRQHandler(void)
{
    u8 num;

    if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)
    {
        num = USART_ReceiveData(USART2);

        if(usart2_count < sizeof(usart2_buff) - 1)    //边界判断
        {
            usart2_buff[usart2_count++] = num;
        }
    }

    if(USART_GetITStatus(USART2, USART_IT_IDLE) != RESET)
    {
        // 先读SR，再读DR，清除IDLE
        num = USART2->SR;
        num = USART2->DR;

        usart2_buff[usart2_count] = '\0';
        usart2_flag = 1;
    }
}

void ESP8266_Hard_Reset(void)
{
    GPIO_ResetBits(GPIOA, GPIO_Pin_4);
    Delay_ms(20);
    GPIO_SetBits(GPIOA, GPIO_Pin_4);
    Delay_ms(400);	// 缩短ESP上电等待
}

void Wifi_SendString(char *str)
{
	while(*str != '\0')
	{
		USART_SendData(USART2, *str++);
		while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET);
	}
}

void Wifi_Clear(void)
{
	memset(usart2_buff, 0, sizeof(usart2_buff));
	usart2_count = 0;
}

u8 Wifi_Send_Check(char *buff, u16 count, u16 time, char *ack)
{
	u16 i = 0;
	for(i = 0; i < count; i++)
	{
		Wifi_Clear();
		printf("%s\r\n",buff);
		Wifi_SendString(buff);
		Delay_ms(time);
		printf("%s", usart2_buff);
		if(strstr((const char*)usart2_buff, ack) != NULL)
		{
			return 1;
		}
	}
	return 0;
}

void Wifi_Set()
{
	JQ8900_PlayFile(8);
	ESP8266_Hard_Reset();        //先复位启动
	Delay_ms(1000);
	Wifi_Clear();
	
	//0 设置WIFI模式 STA+AP
	while(Wifi_Send_Check((char *)SendData[0], 8, 1000, "OK") == 0)
	{
		printf("设置WIFI模式失败\r\n");
	}
	printf("WIFI模式设置成功\r\n");
	
	//1 设置AP属性
	while(Wifi_Send_Check((char *)SendData[1], 8, 600, "OK") == 0)
	{
		printf("设置AP属性失败\r\n");
	}
	printf("AP属性设置成功\r\n");
	
	//2 设置AP IP地址
	while(Wifi_Send_Check((char *)SendData[2], 8, 600, "OK") == 0)
	{
		printf("设置AP IP地址失败\r\n");
	}
	printf("AP IP地址设置成功\r\n");
	
	//3 设置多连接
	while(Wifi_Send_Check((char *)SendData[3], 8, 600, "OK") == 0)
	{
		printf("设置多连接失败\r\n");
	}
	printf("多连接设置成功\r\n");
	
	//4 建立TCP服务器
	while(Wifi_Send_Check((char *)SendData[4], 8, 600, "OK") == 0)
	{
		printf("建立TCP服务器失败\r\n");
	}
	printf("TCP服务器建立成功\r\n");
	
	//5 连接到WIFI网络 xydxz
	while(Wifi_Send_Check((char *)SendData[5], 8, 2000, "OK") == 0)
	{
			printf("连接WIFI网络失败\r\n");
	}
	printf("连接WIFI网络成功\r\n");
	
	//6 查询IP地址
	while(Wifi_Send_Check((char *)SendData[6], 8, 1500, "OK") == 0)
	{
		printf("查询IP地址失败\r\n");
	}
	printf("查询IP地址成功\r\n");
	
	//7 建立TCP连接
	while(Wifi_Send_Check((char *)SendData[7], 8, 800, "OK") == 0)
	{
		printf("建立TCP连接失败\r\n");
	}
	printf("建立TCP连接成功\r\n");
	
	Delay_ms(7);
	JQ8900_PlayFile(9);
	printf("WIFI设置成功\r\n");
}

