#ifndef __485_H__
#define __485_H__

#include "stm32f10x.h"   
#define RS485_REC_MOD()    GPIO_ResetBits(GPIOA, GPIO_Pin_12)
#define RS485_SEND_MOD()   GPIO_SetBits(GPIOA, GPIO_Pin_12)

typedef struct 
{
	u8 rxbuf[10];   //存储接收到的数据
	u8 rxlen;       //接收数据的长度
	u8 rxflag;      //接收完成标志位
}__RS485;

extern __RS485 rs485;

void USART3_485_Init(u32 Bount);
void uart3_String(u8 * data,u32 len);
void RS485_Send_Byte(u8 data);


#endif

