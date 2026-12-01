#ifndef __SPI_H__
#define __SPI_H__
#include "stm32f10x.h" 

void SPI_2_Init(void);
/* 切换模式前，OLED和RC522的片选都必须保持高电平。 */
void SPI2_SetOLEDMode(void);
void SPI2_SetRC522Mode(void);
u8 SPI_Read_Write_Byte(u8 Data);
#endif
