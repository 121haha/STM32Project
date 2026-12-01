#include "spi.h"

/****************************************************************************************
函数功能：SPI2初始化函数
硬件接口：
	SPI2_SCLK -------- PB13,SPI时钟引脚----复用推挽输出
	SPI2_MOSI -------- PB15,SPI输出引脚----复用推挽输出
	SPI2_MISO -------- PB14,SPI输入引脚----浮空输入
****************************************************************************************/
void SPI_2_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	//SPI2_SCLK引脚初始化
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);  				//开启B口时钟
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;  						//复用推挽输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;  									//引脚
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;  						//速度50MHZ
	GPIO_Init(GPIOB, &GPIO_InitStructure);	
	
	//SPI2_MISO引脚初始化
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IN_FLOATING;  			//浮空输入
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14;  									//引脚
	GPIO_Init(GPIOB, &GPIO_InitStructure);		
	
	//SPI2_MOSI引脚初始化
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;  						//复用推挽输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15;   									//引脚
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;   					//速度50MHZ
	GPIO_Init(GPIOB, &GPIO_InitStructure);	
	
	
	//SPI控制器进行初始化
	SPI_InitTypeDef SPI_InitStructure;
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2,ENABLE);						//使能
	SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2;//波特率
	SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;									//相位在时钟第二个电平发送数据
	SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;										//极性时钟空闲状态为高电平
	SPI_InitStructure.SPI_CRCPolynomial = 7;								//CRC不采用校验
	SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;							//8 位数据帧
	SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;//双线双向模式全双工
	SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;						//先发高位
	SPI_InitStructure.SPI_Mode = SPI_Mode_Master;									//主机模式STM32主机
	SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;											//软件从设备管理
	SPI_Init(SPI2, &SPI_InitStructure);
	SPI_Cmd(SPI2,ENABLE);

}
/**************************************************************************
函数功能：SPI2的读写函数
函数参数：
	Data：发送的数据
函数返回值：接收的数据
**************************************************************************/
u8 SPI_Read_Write_Byte(u8 Data)
{
	while(SPI_I2S_GetFlagStatus(SPI2,SPI_I2S_FLAG_TXE)==RESET);   //判断发送缓冲区是否为空
	SPI_I2S_SendData(SPI2,Data);   																//发送数据
	while(SPI_I2S_GetFlagStatus(SPI2,SPI_I2S_FLAG_RXNE)==RESET);  //判断接收缓冲区是否有数据
	return SPI_I2S_ReceiveData(SPI2);   													//返回接收到的数据
}


/* 仅在两次传输之间切换模式，切换前两个器件的片选都必须为高电平。
 * 必须先调用 SPI_2_Init()；切换时不重复初始化 GPIO。
 */
static void SPI2_SetMode(u16 polarity, u16 phase, u16 prescaler)
{
    u16 mask = SPI_CPOL_High | SPI_CPHA_2Edge | SPI_BaudRatePrescaler_256;
    u16 config = polarity | phase | prescaler;

    /* 等待发送缓冲区为空，并确认最后一位已经传输完成。 */
    while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_TXE) == RESET);
    while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_BSY) == SET);

    /* 配置不变时直接返回；需要切换时先关闭SPI，再修改极性、相位和分频。 */
    if ((SPI2->CR1 & mask) != config)
    {
        SPI_Cmd(SPI2, DISABLE);
        SPI2->CR1 = (SPI2->CR1 & (u16)~mask) | config;
        SPI_Cmd(SPI2, ENABLE);
    }
}

void SPI2_SetOLEDMode(void)
{
    /* OLED 使用模式3，保持原来的2分频速度。 */
    SPI2_SetMode(SPI_CPOL_High, SPI_CPHA_2Edge,
                 SPI_BaudRatePrescaler_2);
}

void SPI2_SetRC522Mode(void)
{
    /* RC522 使用模式0；当 PCLK1 为36MHz时，16分频得到2.25MHz。 */
    SPI2_SetMode(SPI_CPOL_Low, SPI_CPHA_1Edge,
                 SPI_BaudRatePrescaler_16);
}

