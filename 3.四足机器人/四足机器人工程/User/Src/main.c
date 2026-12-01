#include "stm32f10x.h"
#include "delay.h" 
#include "gpio.h"
#include "usart.h"
#include "jq8900.h"
#include "wifi.h"
#include "pwm.h"
#include "src_ctrl.h"
#include "robot_state.h"
#include "wifitime.h"
#include "adc_vcc.h"
#include "dma.h"

ROBOT_INFO robot;

int main(void)
{
	float vbus = 0;
	Delay_Config();				//—” ±≥ı ºªØ
	WifiTime_Config();
	Adc1_Init();
	ADC_DMA_SRAM();
	USART1_Init(115200);
	JQ8900_UART5_Init();
	JQ8900_SetVolume(30);
	JQ8900_PlayFile(10);
	ESP8266_USART2_Init(115200);
	ADC_GetVal(&vbus);
	printf("battery:%.2f%%\r\n",vbus);
	SRC_Init();
	Wifi_Set();
	while(1)	
	{
		if(usart2_flag == 1)
		{
			printf("%s\r\n", usart2_buff);
			memcpy(robot.tmepbuff, usart2_buff, usart2_count);
			robot.tmepbuff[usart2_count] = '\0';
			printf("%s\r\n",robot.tmepbuff);
			robot.arm_run_flag = 1; 
			usart2_flag =0;
			usart2_count = 0;
			Wifi_Clear();
		}
		Arm_Statejudge(&robot);
		Arm_StateHandle(&robot);
		
	}
}


