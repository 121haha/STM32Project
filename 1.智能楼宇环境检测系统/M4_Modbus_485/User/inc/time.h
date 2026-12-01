#ifndef __TIME_H__
#define __TIME_H__


#include "stm32f4xx.h"  
#include "lcd.h"
#include "ILI9341.h"


void TIM5_Init();
void TIM6_Init(void);
void Time6_ms(u16 arr);
void Time6_us(u16 arr);
void TIM7_Init(u16 arr);

extern u8 TIM5_flag;

#endif

