#include "delay.h" 
//滴答定时器初始化函数

void Delay_Config(void)
{
	//选择时钟源
	SysTick->CTRL &= ~(1 << 2);		//选择外部时钟源用于延时
	//将当前值寄存器清零
	SysTick->VAL = 0;
	//关闭定时器
	SysTick->CTRL &= ~(1 << 0);
}

//ms延时函数
//时钟是外部时钟 它是AHB总线8分频 72M/8=9MHZ
void Delay_ms(u32 ms)
{
	//设置重载值
	SysTick->LOAD = ms * 9000;	//1ms记一次数  9000 ---->0
	//清除标志
	SysTick->CTRL &= ~(1 << 16);
	//开启定时器
	SysTick->CTRL |= (1 << 0);
	//等待定时时间到
	while(!(SysTick->CTRL & (1 << 16)));
	//清除标志
	SysTick->CTRL &= ~(1 << 16);
	//关闭定时器
	SysTick->CTRL &= ~(1 << 0);
}

//us延时函数
//时钟是外部时钟 它是AHB总线8分频 72M/8=9MHZ
void Delay_us(u32 us)
{
	//设置重载值
	SysTick->LOAD = us * 9;	//1us记一次数  9 ---->0
	//清除标志
	SysTick->CTRL &= ~(1 << 16);
	//开启定时器
	SysTick->CTRL |= (1 << 0);
	//等待定时时间到
	while(!(SysTick->CTRL & (1 << 16)));
	//清除标志
	SysTick->CTRL &= ~(1 << 16);
	//关闭定时器
	SysTick->CTRL &= ~(1 << 0);
}



