#include "timer.h"
/*
基本定时器2的初始化
1.开时钟---72Mhz----72000000---APB1
2.设置时基单元(7200 10000)
3.设置UG位，影子寄存器....
4.使能定时器
参数：
psc：分频值
arr：自动重载周期
*/
void TIM2_Init(u16 psc,u16 arr)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct = {0};//定义结构体变量
	NVIC_InitTypeDef NVIC_InitStruct = {0};
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);//开时钟

	TIM_TimeBaseInitStruct.TIM_Period = arr-1;//自动重装载值
	TIM_TimeBaseInitStruct.TIM_Prescaler = psc-1;//设置预分频值
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;//设置向上计数
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStruct);
	
	TIM_SetCounter(TIM2, 0);//设置计数器的初始值
	
//	TIM_SelectOnePulseMode(TIM2, TIM_OPMode_Single);//设置为单次模式
//	TIM_SelectOnePulseMode(TIM2, TIM_OPMode_Repetitive);//设置为循环模式---默认情况下是循环计数
	
	TIM_ARRPreloadConfig(TIM2, ENABLE);//开启影子寄存器（ARR自动重装载）
	TIM_GenerateEvent(TIM2, TIM_EventSource_Update);//开启UG位，把数值更新到影子寄存器
	
	TIM_ITConfig(TIM2, TIM_IT_Update,ENABLE);//开启更新中断
	TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//设置中断优先级分组
	
	//配置中断优先级及中断源
	NVIC_InitStruct.NVIC_IRQChannel = TIM2_IRQn; 
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0; 
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0; 
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStruct); 
	
	TIM_Cmd(TIM2, ENABLE);//定时器2
}
void TIM2_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM2,TIM_IT_Update) == 1)
	{
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
		LED1 = !LED1;
	}
}

TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct = {0};
/*
定时器3初始化函数
*/
void TIM3_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);//开时钟
	
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;//设置向上计数
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStruct);
	
	TIM_Cmd(TIM3, DISABLE);//关闭定时器3
}
/*
72000000  
7200 10000----1s
7200 10000----1000ms

*/
void TIM3_ms(u16 ms)
{
	TIM_TimeBaseInitStruct.TIM_Period = ms * 10;//自动重装载值
	TIM_TimeBaseInitStruct.TIM_Prescaler = 7200-1;//设置预分频值
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStruct);
	
	TIM_SetCounter(TIM3, 0);//设置计数器的初始值
	TIM_ClearFlag(TIM3,TIM_FLAG_Update);
//	TIM_ARRPreloadConfig(TIM3, ENABLE);//开启影子寄存器（ARR自动重装载）
//	TIM_GenerateEvent(TIM3, TIM_EventSource_Update);//开启UG位，把数值更新到影子寄存器
	TIM_Cmd(TIM3,ENABLE);//使能定时器3
	while(!(TIM_GetFlagStatus(TIM3,TIM_FLAG_Update)))
	{
		;
	}
	TIM_ClearFlag(TIM3,TIM_FLAG_Update);
	TIM_Cmd(TIM3, DISABLE);//关闭定时器3
}

void TIM3_us(u16 us)
{
	TIM_TimeBaseInitStruct.TIM_Period = us;//自动重装载值
	TIM_TimeBaseInitStruct.TIM_Prescaler = 72-1;//设置预分频值
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStruct);
	
	TIM_SetCounter(TIM3, 0);//设置计数器的初始值
	TIM_ClearFlag(TIM3,TIM_FLAG_Update);
//	TIM_ARRPreloadConfig(TIM3, ENABLE);//开启影子寄存器（ARR自动重装载）
//	TIM_GenerateEvent(TIM3, TIM_EventSource_Update);//开启UG位，把数值更新到影子寄存器
	TIM_Cmd(TIM3,ENABLE);//使能定时器3
	while(!(TIM_GetFlagStatus(TIM3,TIM_FLAG_Update)))
	{
		;
	}
	TIM_ClearFlag(TIM3,TIM_FLAG_Update);
	TIM_Cmd(TIM3, DISABLE);//关闭定时器3
}

