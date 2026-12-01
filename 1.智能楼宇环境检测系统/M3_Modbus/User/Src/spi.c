#include "spi.h"

/**********************************************
函数功能：SPI初始化
硬件接口：
CS-----PB0 ----通用推挽输出
SPI1_MOSI-----PA7 -------推挽复用输出
SPI1_MISO-----PA6 -------浮空、带上拉输入
SPI1_SCK------PA5 -------推挽复用输出

SPI配置：
SPI模式：模式0（0,0）模式3（1,1）
高位在前
8位数据位
**********************************************/
void SPI1_W25qxx_Init()
{
	GPIO_InitTypeDef GPIO_InitStruct;
	SPI_InitTypeDef SPI_InitStruct;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1|RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB,ENABLE );  //使能AB口时钟
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0; //选中管脚0
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;  //推挽输出
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_10MHz;  //输出速度10MHZ
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	GPIO_SetBits(GPIOB,GPIO_Pin_0);  //片选管脚初始电平为高电平
		
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_5 |GPIO_Pin_7; //选中管脚7/5
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;  //复用推挽输出
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_10MHz;  //输出速度10MHZ
	GPIO_Init(GPIOA,&GPIO_InitStruct);


	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6; //选中管脚7/5
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;  //浮空输入
	GPIO_Init(GPIOA,&GPIO_InitStruct);	
	
	SPI_InitStruct.SPI_Direction = SPI_Direction_2Lines_FullDuplex;  //全双工模式
	SPI_InitStruct.SPI_Mode = SPI_Mode_Master;  //设置为主机模式
	SPI_InitStruct.SPI_DataSize = SPI_DataSize_8b;  // 8位数据位
	SPI_InitStruct.SPI_CPHA = SPI_CPHA_1Edge;  //奇边沿采集
	SPI_InitStruct.SPI_CPOL = SPI_CPOL_Low;    //时钟初始状态为低电平
	SPI_InitStruct.SPI_NSS = SPI_NSS_Soft;   //软件管理片选
	SPI_InitStruct.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_4;   //4分频  72MHZ/4 = 18MHZ
	SPI_InitStruct.SPI_FirstBit = SPI_FirstBit_MSB;  //先传高位		
	SPI_Init(SPI1,&SPI_InitStruct);  //SPI初始化
	
	SPI_Cmd(SPI1,ENABLE ); // 使能SPI1
}



/*************************************
函数功能：SPI读写函数
函数参数：写的数据
函数返回值：读到的数据
*************************************/
u8 SPI_Write_Read_Byte(u8 data)
{
	u8 temp = 0;
	while(!(SPI_I2S_GetFlagStatus(SPI1,SPI_I2S_FLAG_TXE)))
	{
		//轮询检测发送缓冲区是否为空
	}
	SPI_I2S_SendData(SPI1,data); //发送数据
	while(!(SPI_I2S_GetFlagStatus(SPI1,SPI_I2S_FLAG_RXNE)))
	{
		//轮询检测接收缓冲区是否为满
	}
	temp = SPI_I2S_ReceiveData(SPI1);
	return temp;
}



/********************* SPI初始化函数 ********************/
void SPI_2_Init(void)
{
	SPI_InitTypeDef SPI_InitStruct;
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2,ENABLE);   //使能SPI2时钟
	
	SPI_InitStruct.SPI_Direction = SPI_Direction_2Lines_FullDuplex;  //全双工模式
	SPI_InitStruct.SPI_Mode = SPI_Mode_Master;  //设置为主机模式
	SPI_InitStruct.SPI_DataSize = SPI_DataSize_8b;  // 8位数据位
	SPI_InitStruct.SPI_CPHA = SPI_CPHA_2Edge;  //偶边沿采集
	SPI_InitStruct.SPI_CPOL = SPI_CPOL_High;    //时钟初始状态为高电平
	SPI_InitStruct.SPI_NSS = SPI_NSS_Soft;   //软件管理片选
	SPI_InitStruct.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_4;   //4分频  72MHZ/4 = 18MHZ
	SPI_InitStruct.SPI_FirstBit = SPI_FirstBit_MSB;  //先传高位		
	SPI_Init(SPI2,&SPI_InitStruct);  //SPI初始化
	
	SPI_Cmd(SPI2,ENABLE ); // 使能SPI2
}

/********************* SPI字节数据传输函数 *******************
SPI是一个数据交换协议，发送一个字节，必然可以接收到一个字节
*************************************************************/
u8 SPI2_Read_Write_Byte(u8 data)
{
	u8 temp = 0;
	while(!(SPI_I2S_GetFlagStatus(SPI2,SPI_I2S_FLAG_TXE)))
	{
		//轮询检测发送缓冲区是否为空
	}
	SPI_I2S_SendData(SPI2,data); //发送数据
	while(!(SPI_I2S_GetFlagStatus(SPI2,SPI_I2S_FLAG_RXNE)))
	{
		//轮询检测接收缓冲区是否为满
	}
	temp = SPI_I2S_ReceiveData(SPI2);
	return temp;
}

