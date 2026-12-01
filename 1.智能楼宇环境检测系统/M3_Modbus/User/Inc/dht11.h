#ifndef __DHT11_H__
#define __DHT11_H__




#include "stm32f10x.h"                  // Device header
#include "io_bit.h"  
#include "time.h"
#include "modbus.h"

#define DHT11_SDA_L GPIO_ResetBits(GPIOB, GPIO_Pin_6)
#define DHT11_SDA_H GPIO_SetBits(GPIOB, GPIO_Pin_6)

void DHT11_Pin_Init(void);
u8 DHT11_START_ACK(void);
u8 DHT11_READ_BIT(void);
u8 DHT11_READ_BYTE(void);
void DHT11_Get_Val();

#endif



