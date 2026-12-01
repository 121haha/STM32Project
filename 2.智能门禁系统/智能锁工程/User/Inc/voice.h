#ifndef __VOICE_H__
#define __VOICE_H__

#include "stm32f10x.h"                  // Device header
#include "timer.h"

#define VOICE_DATA_H GPIO_SetBits(GPIOB, GPIO_Pin_0)
#define VOICE_DATA_L GPIO_ResetBits(GPIOB, GPIO_Pin_0)

void Voice_Init(void);
u8 Voice_WaitBusy(u16 time);
void Voice_Start(void);
void Voice_Send_High(void);
void Voice_Send_Low(void);
void Voice_Send_Data(u8 data);










#endif
