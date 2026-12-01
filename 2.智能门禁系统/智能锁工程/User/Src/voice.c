#include "voice.h"

/*
语音模块初始化函数
PB0---VO_DATA
PB1---VO_BUSY
*/

void Voice_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;  //定义结构体变量
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);  //使能B口时钟
	
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;   
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;  //推挽输出
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;  //输出速度为50MHZ
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1;   
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;  //浮空输入
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	GPIO_ResetBits(GPIOB, GPIO_Pin_0);  //初始电平为低电平
}

/*
语音播放空闲函数 
0---空闲
1---超时
*/
u8 Voice_WaitBusy(u16 time)
{
	u16 t = 0;
	TIM3_ms(30);  //上电延时
	while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 1)
	{
		TIM3_ms(1);
		t++;
		if(t >= time)
		{
			return 1; //超时
		}
	}
	return 0;
}



//同步头函数
void Voice_Start(void)
{
	VOICE_DATA_H;							//数据线拉高8ms
	TIM3_ms(8);
	VOICE_DATA_L;							//数据线拉低1ms
	TIM3_ms(1);
}

//数字1表示
void Voice_Send_High(void)
{//1ms=1000us
	VOICE_DATA_H;				//先拉高
	TIM3_us(1500);				//1.5ms的高电平
	VOICE_DATA_L;				//拉低
	TIM3_us(500);				//0.5ms的低电平
}

//数字0表示

void Voice_Send_Low(void)
{
	VOICE_DATA_H;			
	TIM3_us(500);				//0.5ms的高电平
	VOICE_DATA_L;
	TIM3_us(1500);				//1.5ms的低电平
}

//传输数据函数，高位在前，低位在后
void Voice_Send_Data(u8 data)
{
	int i ;
	Voice_Start();              //每发送一个信号前都要有一个同步头
	for(i=0;i<8;i++)            //协议码为8位数据  先发送高位最低位
	{
		if(data & 0x80)        //0x80 (1000 0000 && data)
		{
			Voice_Send_High();  //发送数据“1” 1.5ms高+0.5ms低
		}
		else
		{
			Voice_Send_Low();   //发送数据“0” 0.5ms高+1.5ms低
		}
		data<<=1;           //先发送高位最低位  进行左移操作
	}
	VOICE_DATA_L;   //发送完数据后，一直保持数据线为低电平状态
}

