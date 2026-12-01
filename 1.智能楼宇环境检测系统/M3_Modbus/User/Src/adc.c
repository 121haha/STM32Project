#include "adc.h"
#include "dma.h"
#include "modbus.h"


/**************************************
函数功能：ADC初始化
硬件接口：
GZ_ADC-----PA3---ADC1_IN3/ADC2_IN3
MQ2_ADC-----PA2---ADC1_IN2/ADC2_IN2
MQ135_ADC-----PA1---ADC1_IN1/ADC2_IN1
配置步骤：
1、配置GPIO
2、adc
**************************************/
void ADC_GZ_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;  //定义结构体变量
	ADC_InitTypeDef ADC_InitStruct;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1,ENABLE);  //使能A口时钟
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_3|GPIO_Pin_2|GPIO_Pin_1;   //端口为1口
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AIN;  //模拟
	GPIO_Init(GPIOA,&GPIO_InitStruct);

	//ADC
	ADC_InitStruct.ADC_Mode = ADC_Mode_Independent; //独立工作模式
	ADC_InitStruct.ADC_ScanConvMode = ENABLE; //工作在模式（扫描）
	ADC_InitStruct.ADC_ContinuousConvMode = ENABLE; //工作在模式（连续）
	ADC_InitStruct.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None; //有SWSTART触发
	ADC_InitStruct.ADC_DataAlign = ADC_DataAlign_Right; //数据右对齐
	ADC_InitStruct.ADC_NbrOfChannel = 3; //3个规则组转换通道
	
	ADC_Init(ADC1,&ADC_InitStruct);
	
	ADC_RegularChannelConfig(ADC1,ADC_Channel_1,1,ADC_SampleTime_239Cycles5); //MQ135
	ADC_RegularChannelConfig(ADC1,ADC_Channel_2,2,ADC_SampleTime_239Cycles5); //MQ2
	ADC_RegularChannelConfig(ADC1,ADC_Channel_3,3,ADC_SampleTime_239Cycles5); //GZ
	

	ADC_DMACmd(ADC1,ENABLE); //使能ADC模块的DMA功能
	
	ADC_Cmd(ADC1,ENABLE); //使能ADC模块
	
	ADC_ResetCalibration(ADC1); //设置复位校准
	while(ADC_GetResetCalibrationStatus(ADC1))
	{//此函数返回值如果为0则表示校准成功
		//轮询等待校准成功
	}
	ADC_StartCalibration(ADC1); //设置AD校准
	while(ADC_GetCalibrationStatus(ADC1))
	{
		//轮询检测AD校准是否成功
	}
	ADC_SoftwareStartConvCmd(ADC1,ENABLE); //软件启动
}

u16 adc_buff[300] = {0};

void ADC_GetVal()
{
	ADC_DMA_Val(); //等待DMA搬运完成
	u8 i = 0;
	u32 sum1 = 0,sum2 = 0,sum3 = 0;

	//处理数据--分三波---滑动平均滤波
	for(i = 0;i < 100;i++)
	{
		sum1 += adc_buff[3 * i + 0];
		sum2 += adc_buff[3 * i + 1];
		sum3 += adc_buff[3 * i + 2];
	}
	sum1 /= 100;
	sum2 /= 100;
	sum3 /= 100;
	
	reg[0] = sum1;   //mq135
	reg[1] = sum2;   //mq2
	reg[2] = sum3;   //gz
	
}




/****************************************
函数功能：获取ADC的结果
****************************************/
void ADC_DMA_Val()
{
	while(!(DMA_GetFlagStatus(DMA1_FLAG_TC1)))
	{
		//轮询等待30传输完成
	}
	DMA_ClearFlag(DMA1_FLAG_TC1);//清标志位
}













