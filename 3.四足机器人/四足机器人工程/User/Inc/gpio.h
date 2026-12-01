#ifndef __GPIO_H__
#define __GPIO_H__

#include "stm32f10x.h"
#include "io_bit.h"

#define LED_ON GPIO_ResetBits(GPIOA, GPIO_Pin_8) 
#define LED_OFF GPIO_SetBits(GPIOA, GPIO_Pin_8) 


void LED_Init(void);












#endif
