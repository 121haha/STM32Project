#include "gpio.h"


/****************************************************
函数功能：LED初始化
硬件接口：
PB3----LED1  
PB5----LED2 
****************************************************/
void LED_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};  //定义结构体变量
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);  //使能B口时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);   //PB3默认JTAG引脚，重映射为GPIO
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_5;   //端口为1口
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;  //推挽输出
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;  //输出速度为50MHZ
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	GPIO_SetBits(GPIOB, GPIO_Pin_3);  //初始电平为高电平
	GPIO_SetBits(GPIOB, GPIO_Pin_5);  //初始电平为高电平
}

//KEY1初始化
void KEY_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	//KEY1---PA0---按键按下是低电平
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;  //上拉输入
	GPIO_Init(GPIOA, &GPIO_InitStruct);
}

u8 Key_Scan(void)
{
	static u8 flag = 0;
	if((flag == 0)&&((GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0)) == 0))//判断按键是否按键
	{
		//标志位置一并且消抖
		flag = 1;
		TIM3_ms(1000);
		//再次判断按键是否按下----判断到底是哪个按键按下
		if((GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0)) == 0)
		{
			return 1;
		}
	}
	//松手操作
	else if((GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0)) == 1)
	{
		flag = 0;
	}
	return  0;
}







