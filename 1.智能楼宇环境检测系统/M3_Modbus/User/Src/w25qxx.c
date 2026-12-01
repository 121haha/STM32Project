#include "w25qxx.h"
#include "spi.h"

/**************************************************
函数功能：读取器件ID
函数返回值：读到的ID号
**************************************************/
u16 Read_ID(void)
{
	u16 temp = 0;
	GPIO_ResetBits(GPIOB,GPIO_Pin_0);  //片选拉低
	SPI_Write_Read_Byte(0x90);  //发送读取器件ID指令
	SPI_Write_Read_Byte(0x00);
	SPI_Write_Read_Byte(0x00);
	SPI_Write_Read_Byte(0x00);  //发送24位地址
	

	temp =(SPI_Write_Read_Byte(0x12) << 8);
	temp |= SPI_Write_Read_Byte(0x12); 
	GPIO_SetBits(GPIOB,GPIO_Pin_0);   //片选拉高
	
	return temp;
}

/****************************************************
函数功能：读数据函数
函数参数：
	*Read_Buff：作为出口参数，保存读取到的数据
	Read_Adder：读取数据的地址
	Read_Size：读取数据的个数
函数返回值：无
****************************************************/
void Read_Data(u32 Read_Adder,u8 Read_Size,char *Read_Buff)
{
	int i;
	GPIO_ResetBits(GPIOB,GPIO_Pin_0);  //片选拉低
	SPI_Write_Read_Byte(0x03);  //
	SPI_Write_Read_Byte(Read_Adder >>16);
	SPI_Write_Read_Byte(Read_Adder >>8);
	SPI_Write_Read_Byte(Read_Adder >>0);
	for(i = 0 ; i < Read_Size ; i++)
	{
		Read_Buff[i] = SPI_Write_Read_Byte(0x12);
	}
	GPIO_SetBits(GPIOB,GPIO_Pin_0);   //片选拉高
}
/****************************************************
函数功能：写使能
****************************************************/
void Write_Enable()
{
	GPIO_ResetBits(GPIOB,GPIO_Pin_0);  //片选拉低
	SPI_Write_Read_Byte(0x06);  
	GPIO_SetBits(GPIOB,GPIO_Pin_0);   //片选拉高
}

/****************************************************
函数功能：页编程指令
函数参数：
	*Write_Buff;  需要写入的数据
	Write_Adder：需要写入的地址
	Write_Size：写入数据的个数
函数返回值：无
****************************************************/
void W25QXX_Page_Write(u32 Write_Adder,char *Write_Buff,u8 Write_Size)
{
	int i;
	Write_Enable();  //写使能
	GPIO_ResetBits(GPIOB,GPIO_Pin_0);  //片选拉低
	SPI_Write_Read_Byte(0x02);
	SPI_Write_Read_Byte(Write_Adder >> 16);
	SPI_Write_Read_Byte(Write_Adder >> 8);
	SPI_Write_Read_Byte(Write_Adder >> 0);
	for(i = 0 ; i <Write_Size; i++)
	{
		 SPI_Write_Read_Byte(Write_Buff[i]);
	}
	GPIO_SetBits(GPIOB,GPIO_Pin_0);   //片选拉高
	Read_Busy();
}

/***************************************************
函数功能：检测BUSY位
***************************************************/
void Read_Busy()
{
	while((Read_Status() & 0x01) == 1)
	{
		//轮询等待BUSY位清零
	}
}

/***************************************************
函数功能：读状态寄存器
***************************************************/
u8 Read_Status()
{
	u8 Read_Temp;
	GPIO_ResetBits(GPIOB,GPIO_Pin_0);  //片选拉低
	SPI_Write_Read_Byte(0x05);  
	Read_Temp = SPI_Write_Read_Byte(0x12);
	GPIO_SetBits(GPIOB,GPIO_Pin_0);   //片选拉高
	return Read_Temp;
}


/*********************************************************
函数功能：扇区擦除指令
函数参数：Sector_Data:需要擦除的第几个扇区
函数返回值：无
*********************************************************/
void Sector_Erase(u32 Sector_Data)
{
	Sector_Data *= 4096;
	Write_Enable();
	GPIO_ResetBits(GPIOB,GPIO_Pin_0);  //片选拉低
	SPI_Write_Read_Byte(0x20); 
	SPI_Write_Read_Byte(Sector_Data >> 16);  
	SPI_Write_Read_Byte(Sector_Data >> 8);  
	SPI_Write_Read_Byte(Sector_Data >> 0);  
	GPIO_SetBits(GPIOB,GPIO_Pin_0);   //片选拉高
	Read_Busy();

}



//擦除整个芯片		  
//等待时间超长...
void W25QXX_Erase_Chip(void)   
{                                   
    Write_Enable();                		   //写使能
    Read_Busy();   
  	GPIO_ResetBits(GPIOB,GPIO_Pin_0);  //片选拉低 
    SPI_Write_Read_Byte(0xC7);  
	GPIO_SetBits(GPIOB,GPIO_Pin_0);   //片选拉高 
	Read_Busy();   				   //等待芯片擦除结束
}   





