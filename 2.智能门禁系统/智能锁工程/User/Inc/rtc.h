#ifndef __RTC_H__
#define __RTC_H__

#include "stm32f10x.h"

/* 初始化低功耗管理接口。 */
void RTC_LowPowerInit(void);

/* 系统空闲时进入 Sleep，等待中断唤醒。 */
void RTC_EnterIdleSleep(void);

#endif
