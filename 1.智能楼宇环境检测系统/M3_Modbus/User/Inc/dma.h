#ifndef __DMA_H__
#define __DMA_H__
#include "stm32f10x.h"  
#include "adc.h"

void DMA_USART_Init(uint32_t *buff,uint16_t size);
void ADC_To_SRAM_Init(void);



#endif




