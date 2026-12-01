#ifndef __ROBOT_STATE_H
#define __ROBOT_STATE_H

#include "stm32f10x.h"
#include "string.h"
#include "delay.h"

//步态步骤枚举
typedef enum
{
    STEP_IDLE = 0,
	STEP_RESET,   //回初始位置状态
    STEP_ACT1,
    STEP_ACT2,
    STEP_ACT3,
    STEP_ACT4,
    STEP_ACT5,
    STEP_ACT6,
    STEP_ACT7,
    STEP_ACT8,
    STEP_ACT9,
    STEP_ACT10,
    STEP_ACT11,
    STEP_ACT12,
}GaitStep;

//动作模式枚举
typedef enum
{
	ARM_RESET = 0,
    ARM_BODYSTOP,
    ARM_FORWARD,
    ARM_TURNLEFT,
    ARM_TURNRIGHT,
    ARM_PUSHUP,
    ARM_HELLO,
    ARM_WIGGLE,
	ARM_DANCE, 
}ArmMode;

//机器人结构体
typedef struct
{
    ArmMode Arm_SelectMode;     //当前选择动作
    GaitStep gait_step;         //步态状态
    uint32_t gait_time_tick;    //时间戳
	uint8_t Arm_NextMode;  //保存归位完成后，要执行的动作
    uint8_t arm_action;
    uint8_t arm_run_flag;
    char tmepbuff[256];
}ROBOT_INFO;

extern ROBOT_INFO robot; //外部声明

void Arm_Statejudge(ROBOT_INFO *dev);
void Arm_StateHandle(ROBOT_INFO *dev);


#endif

