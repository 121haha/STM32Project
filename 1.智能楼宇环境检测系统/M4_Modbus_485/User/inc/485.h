#ifndef __485_H__
#define __485_H__
#include "stm32f4xx.h"   

#define RS485_REC_MOD()   (GPIOG->ODR &= ~(1<<8))
#define RS485_SEND_MOD()   (GPIOG->ODR |= (1<<8))
typedef struct 
{
	u8 rxbuf[10];
	u8 rxlen;
	u8 rxflag;
}__RS485;
extern __RS485 rs485;

void USART2_485_Init(u32 Boand, u8 Over8);
void uart2_String(u8 * data,u32 len);
void RS485_Send(u8 data);






#endif



