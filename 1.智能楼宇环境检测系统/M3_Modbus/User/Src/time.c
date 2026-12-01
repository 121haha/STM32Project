#include "time.h"
#include "usart.h"
#include "modbus.h"
/************************************************
函数功能：定时器2初始化函数
函数参数：
************************************************/
void TIM2_Init(u16 arr,u16 psc)
{
	NVIC_InitTypeDef NVIC_InitStruct;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	
	TIM_TimeBaseInitStruct.TIM_Period = arr;   //重装载值
	TIM_TimeBaseInitStruct.TIM_Prescaler =psc-1;  //分频值
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;  //向上计数
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStruct);
	
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);  //使能中断
	
	//NVIC
	NVIC_InitStruct.NVIC_IRQChannel = TIM2_IRQn;  //定时器2中断
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;  //抢占优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;  //响应优先级
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;   //通道使能
	NVIC_Init(&NVIC_InitStruct);
	TIM_Cmd(TIM2,DISABLE );  //失能模块
}

/************************中断服务函数**********************************/
void TIM2_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM2,TIM_IT_Update))
	{
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
		modbus.recTime++;
		if(modbus.recTime >= 8)//8ms
		{
			modbus.finishFlag = 1;//数据接收完毕
			TIM_Cmd(TIM2,DISABLE );  //失能模块
		}
	}
}

u8 TIM4_flag = 0;
void TIM4_Init(u16 arr,u16 psc)
{
	NVIC_InitTypeDef NVIC_InitStruct;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);
	
	TIM_TimeBaseInitStruct.TIM_Period = arr;   //重装载值
	TIM_TimeBaseInitStruct.TIM_Prescaler =psc-1;  //分频值
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;  //向上计数
	TIM_TimeBaseInit(TIM4,&TIM_TimeBaseInitStruct);
	
	TIM_ITConfig(TIM4,TIM_IT_Update,ENABLE);  //使能中断
	
	//NVIC
	NVIC_InitStruct.NVIC_IRQChannel = TIM4_IRQn;  //定时器2中断
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;  //抢占优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;  //响应优先级
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;   //通道使能
	NVIC_Init(&NVIC_InitStruct);
	TIM_Cmd(TIM4,DISABLE); //!!!一定要手动打开定时器
}

/************************中断服务函数**********************************/
void TIM4_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM4,TIM_IT_Update) != RESET)
	{
		TIM_ClearITPendingBit(TIM4,TIM_IT_Update);
		TIM4_flag = 1;
	}
}


/************************************************
函数功能：定时器3初始化函数
函数参数：
************************************************/
TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
void TIM3_Init()
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
	
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;  //向上计数
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStruct);
	
	TIM_Cmd(TIM3,DISABLE);  //失能模块
}

void TIM3_ms(u16 arr)
{
	TIM_TimeBaseInitStruct.TIM_Period = arr*10;   //重装载值
	TIM_TimeBaseInitStruct.TIM_Prescaler =7200-1;  //分频值
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStruct);
	TIM_ClearFlag(TIM3,TIM_FLAG_Update);
	TIM_Cmd(TIM3,ENABLE);  //使能模块
	
	while( !TIM_GetFlagStatus(TIM3,TIM_FLAG_Update))
	{
		
		//轮询状态标志位
	}
	TIM_ClearFlag(TIM3,TIM_FLAG_Update);
	TIM_Cmd(TIM3,DISABLE);  //失能模块
}


void TIM3_us(u16 arr)
{
	TIM_TimeBaseInitStruct.TIM_Period = arr;   //重装载值
	TIM_TimeBaseInitStruct.TIM_Prescaler =72-1;  //分频值
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStruct);
	TIM_ClearFlag(TIM3,TIM_FLAG_Update);
	TIM_Cmd(TIM3,ENABLE);  //使能模块
	
	while( !TIM_GetFlagStatus(TIM3,TIM_FLAG_Update))
	{
		
		//轮询状态标志位
	}
	TIM_ClearFlag(TIM3,TIM_FLAG_Update);
	TIM_Cmd(TIM3,DISABLE);  //失能模块
}







