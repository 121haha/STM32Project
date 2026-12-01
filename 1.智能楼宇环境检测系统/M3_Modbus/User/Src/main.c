#include "stm32f10x.h"                  // Device header
#include "gpio.h"
#include "time.h"
#include "usart.h"
#include "spi.h"
#include "w25qxx.h"
#include "oled.h"
#include "pic.h"
#include "adc.h"
#include "dma.h"
#include "485.h"
#include "string.h"
#include "modbus.h"
#include "dht11.h"

int main()
{ 
	KEY_Init();
	TIM3_Init();
	TIM2_Init(10,7200);
	TIM4_Init(10000,7200);
	TIM_Cmd(TIM4, ENABLE);	//¿ªÆôTIM4
	USART1_Init(115200);
	Modbus_Init();
	ADC_GZ_Init();
	DHT11_Pin_Init();
	ADC_To_SRAM_Init();
	printf("M3Ð¡°å\r\n");
	while(1)
	{
		Modbus_Fun();
	}
}

