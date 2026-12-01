#ifndef __TIME_H__
#define __TIME_H__

#include "stm32f10x.h" 

void TIM2_Init(u16 arr,u16 psc);
void TIM4_Init(u16 arr,u16 psc);
void TIM3_Init();

void TIM3_ms(u16 arr);
void TIM3_us(u16 arr);

extern u8 TIM4_flag;

#endif


