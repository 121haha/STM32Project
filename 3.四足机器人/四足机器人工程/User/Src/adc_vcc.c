#include "adc_vcc.h"
#include "usart.h"

void Adc1_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};//定义一个结构体变量
	ADC_InitTypeDef ADC_InitStruct = {0};//定义一个结构体变量
	//1.开时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_ADC1 ,ENABLE);
	
	//2.配GPIO
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AIN;//模拟输入
	GPIO_Init(GPIOC, &GPIO_InitStruct);
	
	//对ADC进行分频
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);//72/2=12MHz<14MHz

	//3.配置ADC1
	ADC_InitStruct.ADC_Mode = ADC_Mode_Independent;//独立工作模式
	ADC_InitStruct.ADC_ScanConvMode = ENABLE;//连续
	ADC_InitStruct.ADC_ContinuousConvMode = ENABLE;//扫描
	ADC_InitStruct.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;//软件启动转换
	ADC_InitStruct.ADC_DataAlign = ADC_DataAlign_Right;//数据右对齐
	ADC_InitStruct.ADC_NbrOfChannel = 1;//转换的通道个数
	ADC_Init(ADC1,&ADC_InitStruct);
	
	//设置通道、转换顺序、采样的时间
	
	ADC_RegularChannelConfig(ADC1, ADC_Channel_10,1,ADC_SampleTime_239Cycles5);
	
	//使能ADC的DMA搬运功能
	ADC_DMACmd(ADC1, ENABLE);
	
	//4.使能ADC1
	ADC_Cmd(ADC1, ENABLE);
	
	//复位校准和AD校准
	ADC_ResetCalibration(ADC1);//复位校准
	while(ADC_GetResetCalibrationStatus(ADC1))
	{
		;
	}
	ADC_StartCalibration(ADC1);//AD校准
	while(ADC_GetCalibrationStatus(ADC1))
	{
		;
	}
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);//启动软件转换
}


u16 adc_buff[300] = {0};//DMA把搬运的数据放到这个数组当中
/*
函数参数：要获取谁的数据
函数返回值：获取到的数字量---数据寄存器当中的数值
*/

void ADC_GetVal(float *vbus)
{
	float vcc = 0;
	u8 i = 0;
	u32 sum = 0;
	
	//处理数据--分三波
	for(i = 0;i < 100;i++)
	{
		sum += adc_buff[i];
	}
	sum /= 100;
	printf("%d\r\n",sum);
	
	vcc = sum * 3.3 * 6.0 / 4096.0;
	
	*vbus = (vcc - 6.0) / (8.4 - 6.0) * 100.0;
    if(*vbus > 100.0) *vbus = 100.0;
    if(*vbus < 0.0) *vbus = 0.0;
}

