#ifndef __PWM_H__
#define __PWM_H__

#include "stm32f10x.h"

//==================== 定时器时基初始化 ====================
void TIM3_Base_Init(u16 us);
void TIM4_Base_Init(u16 us);
void TIM5_Base_Init(u16 us);

//==================== 通道使能，开启PWM输出 ====================
//pulse：上电初始脉宽
void TIM3_CH1_Enable(u16 pulse);
void TIM3_CH2_Enable(u16 pulse);

void TIM4_CH1_Enable(u16 pulse);
void TIM4_CH2_Enable(u16 pulse);
void TIM4_CH3_Enable(u16 pulse);
void TIM4_CH4_Enable(u16 pulse);

void TIM5_CH1_Enable(u16 pulse);
void TIM5_CH2_Enable(u16 pulse);

//==================== 动态设置舵机脉宽宏（正确） ====================



#define SERVO0_SET(val)     TIM_SetCompare3(TIM4, val)
#define SERVO1_SET(val)     TIM_SetCompare4(TIM4, val)
#define SERVO2_SET(val)     TIM_SetCompare1(TIM4, val)
#define SERVO3_SET(val)     TIM_SetCompare2(TIM4, val)
#define SERVO4_SET(val)     TIM_SetCompare1(TIM3, val)
#define SERVO5_SET(val)     TIM_SetCompare2(TIM3, val)
#define SERVO6_SET(val)     TIM_SetCompare1(TIM5, val)
#define SERVO7_SET(val)     TIM_SetCompare2(TIM5, val)












#endif
