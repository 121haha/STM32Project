#ifndef __ADC_H__
#define __ADC_H__
#include "stm32f10x.h"  

void ADC_GZ_Init(void);
void ADC_GetVal();
void ADC_DMA_Val();


extern u16 adc_buff[300];



#endif




