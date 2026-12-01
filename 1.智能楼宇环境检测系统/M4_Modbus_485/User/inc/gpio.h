#ifndef __GPIO_H__
#define __GPIO_H__

#include "stm32f4xx.h"

/* 按键状态值宏定义 */
#define KEY1    1
#define KEY2    2
#define KEY3    3
#define KEY4    4
#define No_KEY  0

void Led_Init(void);
void Beep_Init(void);
void Key_Init(void);
u8 Key_Scan(void);

#endif
