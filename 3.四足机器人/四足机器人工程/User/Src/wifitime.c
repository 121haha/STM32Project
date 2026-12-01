#include "wifitime.h"
#include "wifi.h"
/*
	定时器2作为WIFI超时接收定时器
*/

void WifiTime_Config(void)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	NVIC_InitTypeDef  NVIC_InitStruct;
	//开启时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);		//使能定时器2时钟
	//定时器结构体配置
	TIM_TimeBaseInitStruct.TIM_Prescaler = 71;
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStruct.TIM_Period = 1000;
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStruct);
	//配置中断
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);//使能定时器中断，设置中断类型为更新中断
	//中断配置
	NVIC_InitStruct.NVIC_IRQChannel=TIM2_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=2;
	NVIC_Init(&NVIC_InitStruct);
	//使能定时器
	TIM_Cmd(TIM2,ENABLE);//使能定时器
}

uint32_t OStime = 0;
//定时器2中断服务函数
void TIM2_IRQHandler(void)
{
	if(TIM_GetFlagStatus(TIM2,TIM_FLAG_Update)==1)//获取定时器2是否为更新中断
	{
		TIM_ClearITPendingBit(TIM2,TIM_FLAG_Update);
		OStime++;
	}
}

uint32_t Get_Tick_ms(void)
{
	return OStime;
}


