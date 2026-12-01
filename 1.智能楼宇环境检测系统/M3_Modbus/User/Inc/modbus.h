#ifndef __MODBUS_H__
#define __MODBUS_H__

#include "stm32f10x.h"  
#include "485.h"


typedef struct{
	u8 myAddr;          //本设备地址
	u8 recBuff[100];    //modbus数据接收缓冲区
	u8 reccount;        //modbus数据接收长度
	u8 finishFlag;      //modbus数据接收完成标志位
	u8 sendBuff[100];   //modbus数据发送缓冲区
	u16 recTime;        //modbus数据间隔时间计数
	
}__MODBUS;

extern u16 reg[128];

extern __MODBUS modbus;

void Modbus_Init(void);

u16 CRC_16( u8 *PuchMsg, u32 UsDataLen );

void Modbus_Fun3(void) ;
void Modbus_Fun(void);




#endif



