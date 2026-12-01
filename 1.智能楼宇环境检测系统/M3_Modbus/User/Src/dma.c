#include "dma.h"
#include "modbus.h"


/***************************************
函数功能：DMA初始化函数
将数组的内容传输给串口上位机
buff----USART->DR
存储器到外设
USART_TX----DMA1_通道4
函数参数：
*buff：存储器的地址
size:传输的次数
****************************************/
void DMA_USART_Init(uint32_t *buff,uint16_t size)
{
	DMA_InitTypeDef DMA_InitStruct; 
	
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE); //使能DMA时钟

	DMA_InitStruct.DMA_PeripheralBaseAddr = (uint32_t)&USART1->DR; //设置外设地址
	DMA_InitStruct.DMA_MemoryBaseAddr =(uint32_t)buff;//存储器地址
	DMA_InitStruct.DMA_DIR = DMA_DIR_PeripheralDST; //外设作为目的
	DMA_InitStruct.DMA_BufferSize = size;//设置传输的次数
	DMA_InitStruct.DMA_PeripheralInc = DMA_PeripheralInc_Disable; //外设地址不自增
	DMA_InitStruct.DMA_MemoryInc = DMA_MemoryInc_Enable; //存储器地址自增
	DMA_InitStruct.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte; //外设数据宽度为8bit
	DMA_InitStruct.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte; //存储器数据宽度为8bit
//	DMA_InitStruct.DMA_Mode = DMA_Mode_Normal; //DMA工作在正常模式（不循环）
	DMA_InitStruct.DMA_Mode = DMA_Mode_Circular; //DMA工作在循环
	DMA_InitStruct.DMA_Priority = DMA_Priority_VeryHigh; //优先级设置为最高
	DMA_InitStruct.DMA_M2M = DMA_M2M_Disable; //非存储器到存储器
	
	DMA_Init(DMA1_Channel4,&DMA_InitStruct);//DMA初始化

	DMA_Cmd(DMA1_Channel4,ENABLE); //使能DMA
}

/**************************************************
函数功能：DMA初始化
说明：
外设到存储器（将ADC的转换结果存到数组里面）
ADC1----DMA1_IN1
GZ MQ2 MQ135 GZ MQ2 MQ135
***************************************************/
void ADC_To_SRAM_Init(void)
{
	DMA_InitTypeDef  DMA_InitStruct;
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE); //开启DMA1时钟
	

	DMA_InitStruct.DMA_PeripheralBaseAddr =(uint32_t) &ADC1->DR;  //设置外设地址
	DMA_InitStruct.DMA_MemoryBaseAddr = (uint32_t)adc_buff; //设置存储器地址
	DMA_InitStruct.DMA_DIR = DMA_DIR_PeripheralSRC; //外设作为源
	DMA_InitStruct.DMA_BufferSize = 300; //传输数据的次数
	DMA_InitStruct.DMA_PeripheralInc = DMA_PeripheralInc_Disable; //外设地址不自增
	DMA_InitStruct.DMA_MemoryInc = DMA_MemoryInc_Enable; //存储器地址递增
	DMA_InitStruct.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;//外设数据宽度为16bit
	DMA_InitStruct.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord; //存储器数据宽度为16bit
	DMA_InitStruct.DMA_Mode = DMA_Mode_Circular; //循环模式
	DMA_InitStruct.DMA_Priority = DMA_Priority_VeryHigh;//优先级设置为最高
	DMA_InitStruct.DMA_M2M = DMA_M2M_Disable; //不是存储器到存储器
	
	DMA_Init(DMA1_Channel1,&DMA_InitStruct);
	
	DMA_Cmd(DMA1_Channel1,ENABLE); //使能DMA1	
}










