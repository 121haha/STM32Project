#ifndef __MODBUS_H__
#define __MODBUS_H__

#include "stm32f4xx.h" 
#include "485.h"

typedef struct{
	u8 slaveAddr;       //从机地址
	u8 recBuff[100];    //modbus数据缓冲区
	u8 reccount;        //modbus数据接收长度
	u8 finishFlag;      //modbus数据接收完成标志位
	u8 sendBuff[100];   //modbus数据发送缓冲区
	u16 recTime;        //modbus数据间隔时间计数
	
}__MODBUS;

extern __MODBUS modbus;;
void Modbus_Init(void);
void Modbus_Fun3(float *mq135, float *mq2, float *gz, u8 *humi, u8 *temp);
u32 CRC16_JiaoYan( u8 *PuchMsg,u32 UsDataLen);




#endif

