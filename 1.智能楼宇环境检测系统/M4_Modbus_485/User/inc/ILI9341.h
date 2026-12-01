#ifndef _ILI9341_H_
#define _ILI9341_H_

#include "stm32f4xx.h"


void LCD_Poin_Init(void);
void LCD_Init(void);
void LCD_ILI9341_CMD(u16 cmmon);
void LCD_ILI9341_Parameter(u16 data);

void LCD_Clear(u16 SX,u16 EX,u16 SY,u16 EY , u16 color );
u16 RGB(u8 R,u8 G,u8 B);
#endif

