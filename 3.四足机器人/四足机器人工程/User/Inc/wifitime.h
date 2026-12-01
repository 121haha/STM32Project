#ifndef __WIFITIME__H__
#define __WIFITIME__H__

#include "stm32f10x.h"
void WifiTime_Config(void);
uint32_t Get_Tick_ms(void);

extern u32 OStime;

#endif
