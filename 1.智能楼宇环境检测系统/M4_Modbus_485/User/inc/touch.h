#ifndef __TOUCH_H__
#define __TOUCH_H__

#include "stm32f4xx.h" 
#include "lcd.h"
#include "time.h"
#include "string.h"
#include "usart.h"

typedef struct 
{
	u16 x;
	u16 y;
}TOUCH_XY;

typedef struct 
{
	float kx;
	float ky;
	s16 bx; //signed short
	s16 by;
}TOUCH_GS;





void TouchInit(void);
u16 Send_Common(u8 common);
TOUCH_XY Get_XY(void );
void Touch_Jiaozhun(void);
TOUCH_XY Touch_Lcd();
TOUCH_XY Touch_Scan();




#endif


