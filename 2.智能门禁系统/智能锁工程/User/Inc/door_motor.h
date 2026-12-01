#ifndef _DOOR_MOTOR_H__
#define _DOOR_MOTOR_H__

#include "stm32f10x.h"

/* 无操作自动锁门时间和单次驱动时间，单位ms。500ms需按机构实测调整。 */
#define LOCK_IDLE_TIMEOUT_MS 30000UL
#define LOCK_MOTOR_RUN_MS      500UL

/* PA4低、PA5高为正转锁门；PA4高、PA5低为反转开门。 */
#define LOCK_OPEN_PA4_HIGH 1


void LOCK_Init(void);
void LOCK_Open(void);
void LOCK_Close(void);
void LOCK_NotifyActivity(void);
void LOCK_Process(void);
/* 查询门锁是否已经上锁。 */
u8 LOCK_IsLocked(void);

/* 兼容原宏，两个输入都会设置，并自动停止电机。 */
#define LOCKOFF LOCK_Open()
#define LOCKON LOCK_Close()

#endif
