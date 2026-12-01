#ifndef __BLUETOOTH_H__
#define __BLUETOOTH_H__

#include "stm32f10x.h"
#include "usart.h"
#include "door_motor.h"
#include <string.h>
#include "voice.h"

#define BT_BUFFER_SIZE 32

/* 串口中断写入本接收缓冲区，主循环取出完整命令后再解析。 */
static volatile char rx_buffer[BT_BUFFER_SIZE];
static volatile u8 rx_index;           //接收数组的下标
static volatile u8 command_ready;      //命令接收完成标志
static volatile u8 rx_overflow;        //接收到的命令超出缓冲区范围


/* 蓝牙串口和控制接口声明；引脚按当前工程原理图连接。 */

void Bluetooth_Init(u32 baud);
u8 Bluetooth_IsConnected(void);
void Bluetooth_EnterATMode(void);
void Bluetooth_ExitATMode(void);
void Bluetooth_SendString(const char *text);
void Bluetooth_Process(void);

#endif
