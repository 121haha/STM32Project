#ifndef __SRC_CTRL_H
#define __SRC_CTRL_H

#include "stm32f10x.h"
#include "robot_state.h"
#include "pwm.h"
#include "wifitime.h"


u16 Servo_Angle2CCR(u16 angle);
void SRC_Init(void);

void Arm_Li(void);
void Arm_Forward(ROBOT_INFO *dev);
void Arm_TurnLeft(ROBOT_INFO *dev);
void Arm_TurnRight(ROBOT_INFO *dev);
void Arm_Push(ROBOT_INFO *dev);
void Arm_SayHello(ROBOT_INFO *dev);
void Arm_Wiggle(ROBOT_INFO *dev);
void Arm_Dance(ROBOT_INFO *dev);

















#endif
