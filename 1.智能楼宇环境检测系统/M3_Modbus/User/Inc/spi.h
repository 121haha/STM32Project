#ifndef __SPI_H__
#define __SPI_H__
#include "stm32f10x.h"     
void SPI1_W25qxx_Init();
u8 SPI_Write_Read_Byte(u8 data);
void SPI_2_Init(void);
u8 SPI2_Read_Write_Byte(u8 data);



#endif


