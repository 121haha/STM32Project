#ifndef __ADC_VCC_H__
#define __ADC_VCC_H__

#include "stm32f10x.h"

void Adc1_Init(void);
void ADC_GetVal(float *vbus);

extern u16 adc_buff[300];















#endif

