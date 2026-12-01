#include "gpio.h"

/****************************************************
函数功能：LED初始化
硬件接口：
PB1----LED1  
PC5----LED2 
****************************************************/
void LED_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;  //定义结构体变量
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB |RCC_APB2Periph_GPIOC,ENABLE);  //使能B口时钟
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1;   //端口为1口
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;  //推挽输出
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;  //输出速度为50MHZ
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_5;   //端口为5口
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;  //推挽输出
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;  //输出速度为50MHZ
	GPIO_Init(GPIOC,&GPIO_InitStruct);
	GPIO_SetBits(GPIOB, GPIO_Pin_1);  //初始电平为高电平
	GPIO_SetBits(GPIOC, GPIO_Pin_5);  //初始电平为高电平
	
/*	   PB1   PB5
	GPIO_InitTypeDef GPIO_InitStruct;  //定义结构体变量
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);  //使能B口时钟
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1 |GPIO_Pin_5;   //端口为1口
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;  //推挽输出
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;  //输出速度为50MHZ
	GPIO_Init(GPIOB,&GPIO_IniCtStruct);
	
	GPIO_SetBits(GPIOB, GPIO_Pin_1 | GPIO_Pin_5);  //初始电平为高电平
*/
	
	
}




/******************************************************
函数功能：KEY初始化函数
硬件接口：PA0----KEY1
******************************************************/
void KEY_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;  //定义结构体变量
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;  //选中管脚0
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;  //浮空输入
	GPIO_Init(GPIOA,&GPIO_InitStruct);
}

void delay(uint32_t num)
{
	while(num--);
}

uint8_t key_scan(void)
{
	static uint8_t flag  = 0;
	if((flag == 0) &&(KEY1 == 0))
	{
		delay(1000);
		flag = 1;
		if(KEY1 == 0)
		{
			return 1;
		}
	}
	else if(KEY1 == 1)
	{
		flag = 0;
	}
	return 0 ;

}






