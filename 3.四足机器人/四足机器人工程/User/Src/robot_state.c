#include "robot_state.h"
#include "src_ctrl.h"
#include "jq8900.h"


void Arm_Statejudge(ROBOT_INFO *dev)
{
    if(dev->arm_run_flag == 1)
    {
        dev->arm_run_flag = 0;

        if(strstr((char *)dev->tmepbuff, "Stop") != NULL)
        {
            dev->Arm_NextMode = ARM_BODYSTOP;
        }
        else if(strstr((char *)dev->tmepbuff, "Forward") != NULL)
        {
            dev->Arm_NextMode = ARM_FORWARD;
            JQ8900_PlayFile(2);
        }
        else if(strstr((char *)dev->tmepbuff, "TurnLeft") != NULL)
        {
            dev->Arm_NextMode = ARM_TURNLEFT;
            JQ8900_PlayFile(3);
        }
        else if(strstr((char *)dev->tmepbuff, "TurnRight") != NULL)
        {
            dev->Arm_NextMode = ARM_TURNRIGHT;
            JQ8900_PlayFile(4);
        }
        else if(strstr((char *)dev->tmepbuff, "Twist") != NULL)
        {
            dev->Arm_NextMode = ARM_WIGGLE;
            JQ8900_PlayFile(5);
        }
        else if(strstr((char *)dev->tmepbuff, "SayHello") != NULL)
        {
            dev->Arm_NextMode = ARM_HELLO;
            JQ8900_PlayFile(10);
        }
        else if(strstr((char *)dev->tmepbuff, "Pushup") != NULL)
        {
            dev->Arm_NextMode = ARM_PUSHUP;
            JQ8900_PlayFile(11);
        }
		else if(strstr((char *)dev->tmepbuff, "Dance") != NULL)
        {
            dev->Arm_NextMode = ARM_DANCE;
            JQ8900_PlayFile(12);
        }
        //先进入归位状态
        dev->Arm_SelectMode = ARM_RESET;
        dev->gait_step = STEP_RESET;
    }
}

void Arm_StateHandle(ROBOT_INFO *dev)
{
    switch(dev->Arm_SelectMode)
    {
        case ARM_RESET:
            switch(dev->gait_step)
            {
                case STEP_RESET:
                    Arm_Li();   //舵机回中位
                    Delay_ms(200); //等待舵机到位
                    dev->Arm_SelectMode = dev->Arm_NextMode; //切换到目标动作
                    if(dev->Arm_SelectMode != ARM_BODYSTOP)
                    {
                        dev->gait_step = STEP_ACT1;
                    }
                    else
                    {
                        dev->gait_step = STEP_IDLE;
                    }
                break;
            }
        break;

        case ARM_BODYSTOP:
            dev->gait_step = STEP_IDLE;
            break;
        case ARM_FORWARD:
            Arm_Forward(dev);
            break;
        case ARM_TURNLEFT:
            Arm_TurnLeft(dev);
            break;
        case ARM_TURNRIGHT:
            Arm_TurnRight(dev);
            break;
        case ARM_PUSHUP:
            Arm_Push(dev);
            break;
        case ARM_HELLO:
            Arm_SayHello(dev);
            break;
        case ARM_WIGGLE:
            Arm_Wiggle(dev);
            break;
		 case ARM_DANCE:
            Arm_Dance(dev);
            break;
		 
        default:
            dev->gait_step = STEP_IDLE;
            Arm_Li();
            break;
    }
}



