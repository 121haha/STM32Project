#ifndef __GPIO_H__
#define __GPIO_H__

#include "stm32f10x.h" 
#include "io_bit.h"


#define LED2 PBout(1)
#define LED1 PCout(5)
#define KEY1   PAin(0)

void LED_Init(void);


void KEY_Init(void);
uint8_t key_scan(void);


#endif



