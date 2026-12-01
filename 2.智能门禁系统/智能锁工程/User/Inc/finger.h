#ifndef __FINGER_H__
#define __FINGER_H__

#include "stm32f10x.h"
#include "door_motor.h"
#include "timer.h"

/* 成功返回码和驱动内部错误码。 */
#define FINGER_OK             0x00
#define FINGER_TIMEOUT        0xE0
#define FINGER_FRAME_ERROR    0xE1
#define FINGER_CHECKSUM_ERROR 0xE2

extern volatile u32 finger_rx_count;

void Finger_Init(u32 baud);
u8 Finger_IsDetected(void);
void Finger_SendCommand(u8 command, u8 parameter);
u8 Finger_WaitResponse(u16 timeout_ms);
u8 Finger_CaptureAndExtract(u8 times);
u8 Finger_Enroll(u8 id);
u8 Finger_Delete(u8 id);
u8 Finger_DeleteAll(void);
u8 Finger_GetUserCount(u8 *count);
u8 Finger_CheckId(u8 id);
u8 Finger_Match(u8 parameter);
u8 Finger_UnlockIfMatched(void);
/** 根据已注册指纹数量选择首次注册或 1:N 比对，并将状态发往 USART1。 */
u8 Finger_ProcessEnrollOrMatch(void);
/** 按指定 ID 追加注册一枚指纹。 */
u8 Finger_AddNew(u8 id);
/** 处理上位机通过 USART1 发送的指纹操作命令。 */
void Finger_ProcessUartCommand(void);

/* 自动检测手指并验证开锁，无参数，无返回值。 */
void Finger_ProcessAuto(void);
#endif
