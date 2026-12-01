#include "src_ctrl.h"

/*
机器人初始化函数
0C°---500
45C°---1000
90C°---1500
135C°---2000
180C°---2500
*/
//角度换算函数
u16 Servo_Angle2CCR(u16 angle)
{
    if(angle > 180)
        angle = 180;

    return 500 + (u16)(((u32)angle * 2000) / 180);
}

//初始化函数
void SRC_Init(void)
{
	TIM3_Base_Init(20000);        //舵机周期是20ms
	TIM4_Base_Init(20000);
	TIM5_Base_Init(20000);
	TIM5_CH1_Enable(Servo_Angle2CCR(90));
	TIM5_CH2_Enable(Servo_Angle2CCR(30));
	TIM3_CH1_Enable(Servo_Angle2CCR(30));
	TIM3_CH2_Enable(Servo_Angle2CCR(90));
	TIM4_CH1_Enable(Servo_Angle2CCR(90));
	TIM4_CH2_Enable(Servo_Angle2CCR(150));
	TIM4_CH3_Enable(Servo_Angle2CCR(150));
	TIM4_CH4_Enable(Servo_Angle2CCR(90));
}

//停止归位
void Arm_Li(void)
{
	SERVO0_SET(Servo_Angle2CCR(150));
	SERVO1_SET(Servo_Angle2CCR(90));
	SERVO2_SET(Servo_Angle2CCR(90));
	SERVO3_SET(Servo_Angle2CCR(150));
	SERVO4_SET(Servo_Angle2CCR(30));
	SERVO5_SET(Servo_Angle2CCR(90));
	SERVO6_SET(Servo_Angle2CCR(90));
	SERVO7_SET(Servo_Angle2CCR(30));
}

//前进 非阻塞，延时80ms
void Arm_Forward(ROBOT_INFO *dev)
{
	uint32_t now = Get_Tick_ms();
	switch(dev->gait_step)
	{
		case  STEP_IDLE: //等待舵机归位稳定 100ms
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO0_SET(Servo_Angle2CCR(100));
				SERVO7_SET(Servo_Angle2CCR(80));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT1;
			}
			break;
		case STEP_ACT1:
			if(now - dev->gait_time_tick >= 80)
			{
				SERVO1_SET(Servo_Angle2CCR(45));
				SERVO6_SET(Servo_Angle2CCR(130));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT2;
			}
			break;
		case STEP_ACT2:
			if(now - dev->gait_time_tick >= 80)
			{
				SERVO0_SET(Servo_Angle2CCR(150));
				SERVO7_SET(Servo_Angle2CCR(30));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT3;
			}
			break;
		case STEP_ACT3:
			if(now - dev->gait_time_tick >= 80)
			{
				SERVO1_SET(Servo_Angle2CCR(135));
				SERVO6_SET(Servo_Angle2CCR(50));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT4;
			}
			break;
		case STEP_ACT4:
			if(now - dev->gait_time_tick >= 80)
			{
				SERVO3_SET(Servo_Angle2CCR(100));
				SERVO4_SET(Servo_Angle2CCR(80));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT5;
			}
			break;
		case STEP_ACT5:
			if(now - dev->gait_time_tick >= 80)
			{
				SERVO5_SET(Servo_Angle2CCR(130));
				SERVO2_SET(Servo_Angle2CCR(45));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT6;
			}
			break;
		case STEP_ACT6:
			if(now - dev->gait_time_tick >= 80)
			{
				SERVO3_SET(Servo_Angle2CCR(150));
				SERVO4_SET(Servo_Angle2CCR(30));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT7;
			}
			break;
		case STEP_ACT7:
			if(now - dev->gait_time_tick >= 80)
			{
				SERVO5_SET(Servo_Angle2CCR(50));
				SERVO2_SET(Servo_Angle2CCR(135));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT8;
			}
			break;
		case STEP_ACT8:
			if(now - dev->gait_time_tick >= 80)
			{
				dev->gait_step = STEP_IDLE;
			}
			break;
		default:
			dev->gait_step = STEP_IDLE;
			break;
	}
}

//左转 非阻塞，延时100ms
void Arm_TurnLeft(ROBOT_INFO *dev)
{
	uint32_t now = Get_Tick_ms();
	switch(dev->gait_step)
	{
		case  STEP_IDLE:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO0_SET(Servo_Angle2CCR(100));
				SERVO7_SET(Servo_Angle2CCR(80));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT1;
			}
			break;
		case STEP_ACT1:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO1_SET(Servo_Angle2CCR(45));
				SERVO6_SET(Servo_Angle2CCR(45));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT2;
			}
			break;
		case STEP_ACT2:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO0_SET(Servo_Angle2CCR(150));
				SERVO7_SET(Servo_Angle2CCR(30));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT3;
			}
			break;
		case STEP_ACT3:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO1_SET(Servo_Angle2CCR(135));
				SERVO6_SET(Servo_Angle2CCR(135));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT4;
			}
			break;
		case STEP_ACT4:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO3_SET(Servo_Angle2CCR(100));
				SERVO4_SET(Servo_Angle2CCR(80));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT5;
			}
			break;
		case STEP_ACT5:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO5_SET(Servo_Angle2CCR(135));
				SERVO2_SET(Servo_Angle2CCR(135));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT6;
			}
			break;
		case STEP_ACT6:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO3_SET(Servo_Angle2CCR(150));
				SERVO4_SET(Servo_Angle2CCR(30));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT7;
			}
			break;
		case STEP_ACT7:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO5_SET(Servo_Angle2CCR(45));
				SERVO2_SET(Servo_Angle2CCR(45));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT8;
			}
			break;
		case STEP_ACT8:
			if(now - dev->gait_time_tick >= 100)
			{
				dev->gait_step = STEP_IDLE;
			}
			break;
		default:
			dev->gait_step = STEP_IDLE;
			break;
	}
}

//右转 非阻塞，延时100ms
void Arm_TurnRight(ROBOT_INFO *dev)
{
	uint32_t now = Get_Tick_ms();
	switch(dev->gait_step)
	{
		case  STEP_IDLE:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO0_SET(Servo_Angle2CCR(100));
				SERVO7_SET(Servo_Angle2CCR(80));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT1;
			}
			break;
		case STEP_ACT1:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO1_SET(Servo_Angle2CCR(135));
				SERVO6_SET(Servo_Angle2CCR(135));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT2;
			}
			break;
		case STEP_ACT2:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO0_SET(Servo_Angle2CCR(150));
				SERVO7_SET(Servo_Angle2CCR(30));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT3;
			}
			break;
		case STEP_ACT3:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO1_SET(Servo_Angle2CCR(45));
				SERVO6_SET(Servo_Angle2CCR(45));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT4;
			}
			break;
		case STEP_ACT4:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO3_SET(Servo_Angle2CCR(100));
				SERVO4_SET(Servo_Angle2CCR(80));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT5;
			}
			break;
		case STEP_ACT5:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO5_SET(Servo_Angle2CCR(45));
				SERVO2_SET(Servo_Angle2CCR(45));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT6;
			}
			break;
		case STEP_ACT6:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO3_SET(Servo_Angle2CCR(150));
				SERVO4_SET(Servo_Angle2CCR(30));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT7;
			}
			break;
		case STEP_ACT7:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO5_SET(Servo_Angle2CCR(135));
				SERVO2_SET(Servo_Angle2CCR(135));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT8;
			}
			break;
		case STEP_ACT8:
			if(now - dev->gait_time_tick >= 100)
			{
				dev->gait_step = STEP_IDLE;
			}
			break;
		default:
			dev->gait_step = STEP_IDLE;
			break;
	}
}

//俯卧撑 非阻塞，延时200ms
void Arm_Push(ROBOT_INFO *dev)
{
	uint32_t now = Get_Tick_ms();
	switch(dev->gait_step)
	{
		case  STEP_IDLE:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO2_SET(Servo_Angle2CCR(135));
				SERVO6_SET(Servo_Angle2CCR(45));
				SERVO3_SET(Servo_Angle2CCR(100));
				SERVO7_SET(Servo_Angle2CCR(80));
				SERVO4_SET(Servo_Angle2CCR(30));
				SERVO0_SET(Servo_Angle2CCR(150));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT1;
			}
			break;
		case STEP_ACT1:
			if(now - dev->gait_time_tick >= 200)
			{
				SERVO4_SET(Servo_Angle2CCR(90));
				SERVO0_SET(Servo_Angle2CCR(90));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT2;
			}
			break;
		case STEP_ACT2:
			if(now - dev->gait_time_tick >= 200)
			{
				dev->gait_step = STEP_IDLE;
			}
			break;
		default:
			dev->gait_step = STEP_IDLE;
			break;
	}
}

//打招呼 非阻塞，延时300ms
void Arm_SayHello(ROBOT_INFO *dev)
{
	uint32_t now = Get_Tick_ms();
	switch(dev->gait_step)
	{
		case  STEP_IDLE:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO0_SET(Servo_Angle2CCR(45));
				SERVO1_SET(Servo_Angle2CCR(135));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT1;
			}
			break;
		case STEP_ACT1:
			if(now - dev->gait_time_tick >= 300)
			{
				SERVO1_SET(Servo_Angle2CCR(45));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT2;
			}
			break;
		case STEP_ACT2:
			if(now - dev->gait_time_tick >= 300)
			{
				dev->gait_step = STEP_IDLE;
			}
			break;
		default:
			dev->gait_step = STEP_IDLE;
			break;
	}
}

//扭动 非阻塞，延时100ms
void Arm_Wiggle(ROBOT_INFO *dev)
{
	uint32_t now = Get_Tick_ms();
	switch(dev->gait_step)
	{
		case  STEP_IDLE:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO3_SET(Servo_Angle2CCR(90));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT1;
			}
			break;
		case STEP_ACT1:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO0_SET(Servo_Angle2CCR(135));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT2;
			}
			break;
		case STEP_ACT2:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO7_SET(Servo_Angle2CCR(90));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT3;
			}
			break;
		case STEP_ACT3:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO3_SET(Servo_Angle2CCR(135));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT4;
			}
			break;
		case STEP_ACT4:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO4_SET(Servo_Angle2CCR(90));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT5;
			}
			break;
		case STEP_ACT5:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO7_SET(Servo_Angle2CCR(45));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT6;
			}
			break;
		case STEP_ACT6:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO0_SET(Servo_Angle2CCR(90));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT7;
			}
			break;
		case STEP_ACT7:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO4_SET(Servo_Angle2CCR(45));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT8;
			}
			break;
		case STEP_ACT8:
			if(now - dev->gait_time_tick >= 100)
			{
				dev->gait_step = STEP_IDLE;
			}
			break;
		default:
			dev->gait_step = STEP_IDLE;
			break;
	}
}

//跳舞 非阻塞，延时200ms
void Arm_Dance(ROBOT_INFO *dev)
{
	uint32_t now = Get_Tick_ms();
	switch(dev->gait_step)
	{
		case  STEP_IDLE:
			if(now - dev->gait_time_tick >= 100)
			{
				SERVO0_SET(Servo_Angle2CCR(100));
				SERVO3_SET(Servo_Angle2CCR(100));
				SERVO4_SET(Servo_Angle2CCR(80));
				SERVO7_SET(Servo_Angle2CCR(80));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT1;
			}
			break;
		case STEP_ACT1:
			if(now - dev->gait_time_tick >= 200)
			{
				SERVO0_SET(Servo_Angle2CCR(125));
				SERVO3_SET(Servo_Angle2CCR(125));
				SERVO4_SET(Servo_Angle2CCR(55));
				SERVO7_SET(Servo_Angle2CCR(55));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT2;
			}
			break;
		case STEP_ACT2:
			if(now - dev->gait_time_tick >= 200)
			{
				SERVO0_SET(Servo_Angle2CCR(150));
				SERVO3_SET(Servo_Angle2CCR(150));
				SERVO4_SET(Servo_Angle2CCR(30));
				SERVO7_SET(Servo_Angle2CCR(30));
				dev->gait_time_tick = now;
				dev->gait_step = STEP_ACT3;
			}
			break;
		case STEP_ACT3:
			if(now - dev->gait_time_tick >= 200)
			{
				dev->gait_step = STEP_IDLE;
			}
			break;
			
		default:
			dev->gait_step = STEP_IDLE;
			break;
	}
}


