#ifndef __USART_H__
#define __USART_H__

#include <stm32f10x.h>      
#include <stdio.h>
extern u8 font_wtite_start;
extern u32 rec_num;
extern u8 rec_sta;
void USART1_Init(u32 Bount);
void USART_1_Send_Str(u8 *Data);

#endif

