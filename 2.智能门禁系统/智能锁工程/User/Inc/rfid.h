#ifndef __RFID_H__
#define __RFID_H__

#include "stm32f10x.h"
#include "spi.h"
#include "timer.h"
#include "stdio.h"
#include "voice.h"

/* 当前原理图接线：PA6 连接 RC522 的 CS，PA7 连接 RC522 的 RST。 */
#define RC522_CS_H()       GPIO_SetBits(GPIOA, GPIO_Pin_6)
#define RC522_CS_L()       GPIO_ResetBits(GPIOA, GPIO_Pin_6)
#define RC522_RST_H()      GPIO_SetBits(GPIOA, GPIO_Pin_7)
#define RC522_RST_L()      GPIO_ResetBits(GPIOA, GPIO_Pin_7)

/* RC522 常用寄存器地址。 */
#define RC522_CommandReg       0x01
#define RC522_ComIEnReg        0x02
#define RC522_ComIrqReg        0x04
#define RC522_ErrorReg         0x06
#define RC522_FIFODataReg      0x09
#define RC522_FIFOLevelReg     0x0A
#define RC522_ControlReg       0x0C
#define RC522_BitFramingReg    0x0D
#define RC522_ModeReg          0x11
#define RC522_TxControlReg     0x14
#define RC522_TxASKReg         0x15
/* 修改：接收增益寄存器，用于初始化48dB接收增益。 */
#define RC522_RFCfgReg         0x26
#define RC522_TModeReg         0x2A
#define RC522_TPrescalerReg    0x2B
#define RC522_TReloadHReg      0x2C
#define RC522_TReloadLReg      0x2D
#define RC522_VersionReg       0x37

/* RC522 内部命令。 */
#define RC522_CMD_IDLE         0x00
#define RC522_CMD_TRANSCEIVE   0x0C
#define RC522_CMD_SOFTRESET    0x0F

/* ISO14443A 卡片命令。 */
#define RC522_PICC_REQIDL      0x26
#define RC522_PICC_ANTICOLL    0x93

/* 函数返回状态。 */
#define RC522_STATUS_OK        0       /* 操作成功 */
#define RC522_STATUS_ERROR     1       /* 通信或协议错误 */
#define RC522_STATUS_TIMEOUT   2       /* 等待卡片响应超时 */

/* 保存卡片 UID 的结构体。当前代码支持4字节 UID 的 M1 卡。 */
typedef struct
{
    u8 uid[5];       /* 前4字节是 UID，第5字节可保存 BCC 校验值 */
    u8 length;       /* UID 的有效长度，当前成功时为4 */
} RC522_UID;

void RC522_SPI_Init(void);
void RC522_Reset(void);
void RC522_Init(void);
void RC522_WriteReg(u8 reg, u8 value);
u8 RC522_ReadReg(u8 reg);
u8 RC522_ReadVersion(void);
void RC522_SetBitMask(u8 reg, u8 mask);
void RC522_ClearBitMask(u8 reg, u8 mask);
void RC522_AntennaOn(void);
void RC522_AntennaOff(void);
/* 修改：receive_capacity必须填写接收数组真实容量，防止越界。 */
u8 RC522_Transceive(u8 *send_data, u8 send_length, u8 *receive_data, u8 receive_capacity, u8 *receive_length);
u8 RC522_Request(u8 request, u8 *buffer);
u8 RC522_Anticoll(RC522_UID *uid);
u8 RC522_ReadUID(RC522_UID *uid);
/* 新增：卡号匹配返回1；Card_Cmp仅在新授权卡出现时返回1。 */
u8 RC522_CheckCard(const RC522_UID *uid);
u8 Card_Cmp(void);

#endif
