#ifndef __PASSWORD_H__
#define __PASSWORD_H__

#include "eeprom.h"
#include "touch_key.h"
#include "oled.h"
#include "voice.h"
#include <string.h>

#define PASSWORD_MIN_LEN  4
#define PASSWORD_MAX_LEN  8

/*
 * EEPROM 内部存储布局：
 * 地址 0：密码长度，0xFF 表示 EEPROM 从未设置密码
 * 地址 1 起：密码 ASCII 字符，例如 '1'、'2'、'3'
 *
 * EEPROM 里的长度字节最后写入，用来标记整条密码已写完。
 */
#define EEPROM_READ_ADDR 0xA4
#define EEPROM_WRITE_ADDR 0xA4
#define EEPROM_PASSWORD_LENGTH_ADDR  0x01
#define EEPROM_PASSWORD_DATA_ADDR    0x02

/* EEPROM 读取结果 */
#define PASSWORD_LOAD_OK       0   /* EEPROM 中有有效密码 */
#define PASSWORD_LOAD_EMPTY    1   /* EEPROM 为空，首次使用 */
#define PASSWORD_LOAD_ERROR    2   /* EEPROM 数据无效 */

/* 状态提示语音码，编号取自你发来的语音表 */
#define VOICE_SET_DOOR_PASSWORD  0x02
#define VOICE_ENTER_NEW_PASSWORD 0x0D
#define VOICE_CONFIRM_NEW        0x0E
#define VOICE_VERIFY_FAILED      0x0F
#define VOICE_PASSWORD_MISMATCH  0x10
#define VOICE_OPERATION_SUCCESS  0x11
#define VOICE_KEY_TONE           0x1D
#define VOICE_HOME               0X18

/*
 * 输入密码时是否播报“输入管理员密码”：
 * 语音表 0x0C 的内容是“请输入管理员密码”。
 * 如果当前保存的是普通开门密码，可将此宏改为 0x00（静音）。
 */
#define VOICE_ENTER_PASSWORD     0x0C

typedef enum
{
    PWD_STATE_FIRST_SET,       /* EEPROM 为空，输入首次密码 */
    PWD_STATE_FIRST_CONFIRM,   /* 再输入一次，确认首次密码 */
    PWD_STATE_NORMAL,          /* 日常输入密码 */
    PWD_STATE_OLD_PASSWORD,    /* 修改密码时验证旧密码 */
    PWD_STATE_NEW_PASSWORD,    /* 输入新密码 */
    PWD_STATE_NEW_CONFIRM,     /* 再次输入新密码确认 */
    PWD_STATE_ERROR            /* EEPROM 数据错误 */
} PasswordState;

void Password_Init(void);
/* 新增：验证当前已加载的密码，正确返回1，错误返回0，不驱动电机。 */
u8 Password_Check(const char *password);
/* 新增：取走一次日常密码验证成功事件；旧密码验证不会产生开门事件。 */
u8 Password_TakeUnlockRequest(void);
void Password_ProcessKey(void);
void Password_ClearEEPROM(void);
void AT24C02_Clear(void);

#endif
