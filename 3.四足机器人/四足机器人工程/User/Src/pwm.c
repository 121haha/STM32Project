#include "pwm.h"

/*
舵机控制
PIN_1:TIM5_CH1---PA0---APB1
PIN_2:TIM5_CH2---PA1---APB1
PIN_3:TIM3_CH1---PA6---APB1
PIN_4:TIM3_CH2---PA7---APB1
PIN_5:TIM4_CH4---PB9
PIN_6:TIM4_CH3---PB8
PIN_7:TIM4_CH2---PB7
PIN_8:TIM4_CH1---PB6
*/
/*
函数参数:
u16 psc:预分频的数值
u16 arr:自动重装载的数值
u16 pulse:写入捕获比较寄存器的数值
*/
//PIN_1:TIM5_CH1---PA0---APB1
//===================== 定时器时基初始化（每个定时器只调用一次）=====================
/**
 TIM3时基初始化
 psc:预分频
 arr:自动重装载
 */
void TIM3_Base_Init(u16 us)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct = {0};
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);  //开启TIM3时钟
	
	TIM_TimeBaseInitStruct.TIM_Prescaler = 72 - 1;        //预分频寄存器
	TIM_TimeBaseInitStruct.TIM_Period    = us - 1;        //自动重装载寄存器
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up; //向上计数
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStruct);
	
	TIM_ARRPreloadConfig(TIM3, ENABLE);   //使能ARR影子寄存器
	TIM_Cmd(TIM3, ENABLE);                //使能TIM3定时器
}

/**
 TIM4时基初始化
 psc:预分频
 arr:自动重装载
 */
void TIM4_Base_Init(u16 us)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct = {0};
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);  //开启TIM4时钟
	
	TIM_TimeBaseInitStruct.TIM_Prescaler = 72 - 1;
	TIM_TimeBaseInitStruct.TIM_Period    = us - 1;
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM4, &TIM_TimeBaseInitStruct);
	
	TIM_ARRPreloadConfig(TIM4, ENABLE);
	TIM_Cmd(TIM4, ENABLE);
}

/**
 TIM5时基初始化
 psc:预分频
 arr:自动重装载
 */
void TIM5_Base_Init(u16 us)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct = {0};
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM5, ENABLE);  //开启TIM5时钟
	
	TIM_TimeBaseInitStruct.TIM_Prescaler = 72 - 1;
	TIM_TimeBaseInitStruct.TIM_Period    = us- 1;
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM5, &TIM_TimeBaseInitStruct);
	
	TIM_ARRPreloadConfig(TIM5, ENABLE);
	TIM_Cmd(TIM5, ENABLE);
}

//==================== TIM3 CH1 PA6 PIN3 ====================
/**
 TIM3_CH1通道使能 PWM输出 PA6 PIN3
 pulse:初始比较值
 */
void TIM3_CH1_Enable(u16 pulse)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	TIM_OCInitTypeDef TIM_OCInitStruct = {0};
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);  //开启GPIOA时钟
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;           //复用推挽输出
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStruct);
	
	TIM_OCInitStruct.TIM_OCMode      = TIM_OCMode_PWM1;     //PWM模式1
	TIM_OCInitStruct.TIM_Pulse       = pulse;               //初始脉宽
	TIM_OCInitStruct.TIM_OCPolarity  = TIM_OCPolarity_High; //有效电平高
	TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OC1Init(TIM3, &TIM_OCInitStruct);
}

//==================== TIM3 CH2 PA7 PIN4 ====================
void TIM3_CH2_Enable(u16 pulse)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	TIM_OCInitTypeDef TIM_OCInitStruct = {0};
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_7;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStruct);
	
	TIM_OCInitStruct.TIM_OCMode      = TIM_OCMode_PWM1;
	TIM_OCInitStruct.TIM_Pulse       = pulse;
	TIM_OCInitStruct.TIM_OCPolarity  = TIM_OCPolarity_High;
	TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OC2Init(TIM3, &TIM_OCInitStruct);
}

//==================== TIM4 CH1 PB6 PIN8 ====================
void TIM4_CH1_Enable(u16 pulse)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	TIM_OCInitTypeDef TIM_OCInitStruct = {0};
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);  //开启GPIOB时钟
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	
	TIM_OCInitStruct.TIM_OCMode      = TIM_OCMode_PWM1;
	TIM_OCInitStruct.TIM_Pulse       = pulse;
	TIM_OCInitStruct.TIM_OCPolarity  = TIM_OCPolarity_High;
	TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OC1Init(TIM4, &TIM_OCInitStruct);
}

//==================== TIM4 CH2 PB7 PIN7 ====================
void TIM4_CH2_Enable(u16 pulse)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	TIM_OCInitTypeDef TIM_OCInitStruct = {0};
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_7;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	
	TIM_OCInitStruct.TIM_OCMode      = TIM_OCMode_PWM1;
	TIM_OCInitStruct.TIM_Pulse       = pulse;
	TIM_OCInitStruct.TIM_OCPolarity  = TIM_OCPolarity_High;
	TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OC2Init(TIM4, &TIM_OCInitStruct);
}

//==================== TIM4 CH3 PB8 PIN6 ====================
void TIM4_CH3_Enable(u16 pulse)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	TIM_OCInitTypeDef TIM_OCInitStruct = {0};
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_8;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	
	TIM_OCInitStruct.TIM_OCMode      = TIM_OCMode_PWM1;
	TIM_OCInitStruct.TIM_Pulse       = pulse;
	TIM_OCInitStruct.TIM_OCPolarity  = TIM_OCPolarity_High;
	TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OC3Init(TIM4, &TIM_OCInitStruct);
}

//==================== TIM4 CH4 PB9 PIN5 ====================
void TIM4_CH4_Enable(u16 pulse)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	TIM_OCInitTypeDef TIM_OCInitStruct = {0};
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	
	TIM_OCInitStruct.TIM_OCMode      = TIM_OCMode_PWM1;
	TIM_OCInitStruct.TIM_Pulse       = pulse;
	TIM_OCInitStruct.TIM_OCPolarity  = TIM_OCPolarity_High;
	TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OC4Init(TIM4, &TIM_OCInitStruct);
}

//==================== TIM5 CH1 PA0 PIN1 ====================
void TIM5_CH1_Enable(u16 pulse)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	TIM_OCInitTypeDef TIM_OCInitStruct = {0};
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStruct);
	
	TIM_OCInitStruct.TIM_OCMode      = TIM_OCMode_PWM1;
	TIM_OCInitStruct.TIM_Pulse       = pulse;
	TIM_OCInitStruct.TIM_OCPolarity  = TIM_OCPolarity_High;
	TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OC1Init(TIM5, &TIM_OCInitStruct);
}

//==================== TIM5 CH2 PA1 PIN2 ====================
void TIM5_CH2_Enable(u16 pulse)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	TIM_OCInitTypeDef TIM_OCInitStruct = {0};
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStruct);
	
	TIM_OCInitStruct.TIM_OCMode      = TIM_OCMode_PWM1;
	TIM_OCInitStruct.TIM_Pulse       = pulse;
	TIM_OCInitStruct.TIM_OCPolarity  = TIM_OCPolarity_High;
	TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OC2Init(TIM5, &TIM_OCInitStruct);
}









