#ifndef __WIFI_H__
#define __WIFI_H__


#include "stm32f10x.h"
#include "delay.h"
#include "stdio.h"
#include "usart.h"
#include "string.h"
#include "jq8900.h"

static const char SendData[9][80];

void ESP8266_USART2_Init(u32 Baud);
void ESP8266_Hard_Reset(void);
void Wifi_SendString(char *str);
void Wifi_Clear(void);
u8 Wifi_Send_Check(char *buff, u16 count, u16 time, char *ack);
void Wifi_Set(void);

extern u8 usart2_buff[256];
extern u8 usart2_count;
extern u8 usart2_flag;










#endif

