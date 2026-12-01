#ifndef __TIMER_H__
#define __TIMER_H__

#include "stm32f10x.h"                  // Device header
#include "gpio.h"

void TIM2_Init(u16 psc,u16 arr);
void TIM3_Init(void);
void TIM3_ms(u16 ms);
void TIM3_us(u16 us);






#endif
