#include "dma.h"
/****
函数参数：无
函数返回值：无
函数功能说明：
从外设到存储器的数据：
ADC转换之后的数据搬运到数组adc_buff当中
ADC1使用的是DMA1的通道1
****/
void ADC_DMA_SRAM(void)
{
	DMA_InitTypeDef DMA_InitStruct = {0};
	//开DMA控制器的时钟
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);
	
	//把所用到的通道设置位默认值
	 DMA_DeInit(DMA1_Channel1);
	
	//配置DMA
	DMA_InitStruct.DMA_PeripheralBaseAddr = (u32)&(ADC1->DR);//存放的是外设的地址
	DMA_InitStruct.DMA_MemoryBaseAddr = (u32)adc_buff;//存放的是存储器的地址
	DMA_InitStruct.DMA_DIR = DMA_DIR_PeripheralSRC;//外设作为数据的源地址
	DMA_InitStruct.DMA_BufferSize = 100;//搬运的次数
	DMA_InitStruct.DMA_PeripheralInc = DMA_PeripheralInc_Disable;//外设地址不递增
	DMA_InitStruct.DMA_MemoryInc = DMA_MemoryInc_Enable;//存储器的地址递增
	DMA_InitStruct.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;//外设的数据宽度是16位数据宽度
	DMA_InitStruct.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;//存储器的数据位的宽度是16位
	DMA_InitStruct.DMA_Mode = DMA_Mode_Circular;//循环模式
	DMA_InitStruct.DMA_Priority = DMA_Priority_VeryHigh;//非常高的优先级
	DMA_InitStruct.DMA_M2M = DMA_M2M_Disable;//非存储器到存储器模式
	DMA_Init(DMA1_Channel1, &DMA_InitStruct);
	
	DMA_Cmd(DMA1_Channel1, ENABLE);//使能DMA1的通道1
}



