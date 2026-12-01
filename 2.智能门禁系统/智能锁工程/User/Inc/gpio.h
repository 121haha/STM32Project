#ifndef __GPIO_H__
#define __GPIO_H__

#include "stm32f10x.h"                  // Device header
#include "timer.h"
#include "io_bit.h"

#define LED1 PBout(3)
#define LED2 PBout(5)

void LED_Init(void);
void KEY_Init(void);
u8 Key_Scan(void);



#endif
