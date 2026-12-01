#include "stm32f4xx.h"                  // Device header
#include "usart.h"              
#include "gpio.h"
#include "stdio.h"
#include "485.h"
#include "time.h"
#include "modbus.h"
#include "ib.h"


//M4是主机
int main()
{
	u8 key = 0;
	Key_Init();
	Beep_Init();
	TIM6_Init();  
	TIM7_Init(10);//1MS
	USART_1_Init(115200);
	LCD_Init();
	Modbus_Init();
	printf("M4大板\r\n");
	
	while(1)
	{
		key = Key_Scan();
		if(key != 0)
		{
			key = 0;
			IB_Data_Gatval();
			IB_LCD_Display();
			IB_LCD_Worring();
		}
			
			
	}
	
}






