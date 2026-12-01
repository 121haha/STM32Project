#ifndef __USART_H__
#define __USART_H__

#include "stm32f10x.h"
#include "stdio.h"

void USART1_Init(u32 Baud);
int fputc(int data,FILE *file);


extern u8 usart1_buff[256];
extern u16 usart1_count;
extern u8 usart1_flag;







#endif
