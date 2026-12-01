#ifndef __TOUCH_KEY_H__
#define __TOUCH_KEY_H__

#include "stm32f10x.h"                  // Device header
#include "iic.h"
#include "string.h"

#define BS8116_WR_ADDR 0xA0
#define BS8116_RD_ADDR 0xA1
#define REG_KEYSTATUS0 0x08
 
void IIC_Recv_CapKey(void);
u8 Get_Key(void);
char Key_Input_Process(void);

extern char input_buf[20];    // ‰»Îµƒ√‹¬Î







#endif
