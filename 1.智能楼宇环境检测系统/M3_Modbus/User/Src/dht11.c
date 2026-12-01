#include "dht11.h"
/******
函数参数：无
函数返回值：无
函数功能说明：
DHT11---PB6----APB2--开漏输出
******/
void DHT11_Pin_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct= {0};//定义结构体变量
	//1.开时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	//2.配置IO口的模式、速度
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_OD;//开漏输出
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6;//引脚6
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;//输出速率
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	
}
/*******
函数参数：无
函数返回值：
			0:代表能接收到响应
			1：代表响应出错或未接收到响应
函数功能说明：
主机发送起始信号给DHT11；DHT11响应并准备数据
*******/
u8 DHT11_START_ACK(void)
{
	u32 temp = 0;
	DHT11_SDA_H;
	DHT11_SDA_L;
	TIM3_ms(20);
	DHT11_SDA_H;
	TIM3_us(30);
	
	//读取DHT11发送的响应信号---确保IO处于一个输入状态
	DHT11_SDA_H;//切换成输入状态
	
	while(!(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_6)))
	{
		//读取低电平，并且确保低电平的时间
		temp++;
		TIM3_us(1);
		if(temp >= 100)
		{
			return 1;
		}
	}
	//退出while循环：DHT11发送完成了80us的低电平，开始发送高电平
	temp = 0;
	while((GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_6)))
	{
		//读取高电平，并且确保高电平的时间
		temp++;
		TIM3_us(1);
		if(temp >= 100)
		{
			return 1;
		}
	}
	return 0;
}


/*******
函数参数：无
函数返回值：
0:DHT11发送的数据是0
1:DHT11发送的数据是1
2:数据传输错误
函数功能说明：
判断DHT11发送过来的数据是1还是0
*******/
u8 DHT11_READ_BIT(void)
{
	u32 temp = 0;
	//
	DHT11_SDA_H;
	
	while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_6) && (temp <= 20))
	{
		temp++;//1
		TIM3_us(1);//1
	}
	temp = 0;
	//读取50us低电平
	while((!(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_6))) &&(temp <= 70))
	{
		//读取低电平，并且确保低电平的时间
		temp++;
		TIM3_us(1);
		if(temp >= 55)
		{
			return 2;
		}
	}
	//退出while循环证明读取到高电平
	TIM3_us(40);
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_6) == 0)
	{
		return 0;
	}
	else 
	{
		
		return 1;
	}
	
}
/******
函数参数：无
函数返回值：读取到的一个字节的数据
函数功能说明：读取一个字节的数据
*******/
u8 DHT11_READ_BYTE(void)
{
	u8 i = 0,data = 0,temp = 0;
	for(i = 0;i < 8;i++)
	{
		temp = DHT11_READ_BIT();
		if(temp ==0 || temp ==1)
		{
			data = data <<1;
			data |= temp;
		}
	}
	return data;
}

/******
函数参数：
	输出参数：
u8 *t:获取的温度的数据
u8 *h：获取的湿度的数据
函数返回值：无
函数功能说明：
接收五个字节的数据，并且判断数据是否准确
把对应的温度和湿度的数值传输出去
******/
void DHT11_Get_Val()
{
	u8 i = 0,buff[5] = {0};
	//发送响应函数
	if(DHT11_START_ACK() == 0)
	{
		for(i = 0;i < 5;i++)
		{
			buff[i] = DHT11_READ_BYTE();
		}
		//校验
		if(buff[4] == buff[3]+buff[2]+buff[1]+buff[0])
		{
			reg[3] = buff[0];
			reg[4] = buff[2];	
			
		}
	}
	
	
	
}







