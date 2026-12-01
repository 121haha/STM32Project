#include "ib.h"

float mq135, mq2, gz;
u8 humi, temp;

void IB_Data_Gatval()
{
	Modbus_Fun3(&mq135, &mq2, &gz, &humi, &temp);
	printf("mq135: %.2f\r\n", mq135);
	printf("mq2: %.2f\r\n", mq2);
	printf("gz: %.2f\r\n", gz);
	printf("湿度：%d\r\n", humi);
	printf("温度：%d\r\n", temp);
}

void IB_LCD_Display(void)
{
	char buff[128];
	
	LCD_Dis_String(32, 0, (unsigned char*)"智能楼宇环境监测系统", 000, RGB(255,255,255), 1);
	
	//mq135
	sprintf(buff, "MQ135:%.2f", mq135);
	LCD_Dis_String(10, 32, (unsigned char*)buff, 000, RGB(255,255,255), 1);
	
	//mq2
	sprintf(buff, "MQ2:%.2f", mq2);
	LCD_Dis_String(10, 64, (unsigned char*)buff, 000, RGB(255,255,255), 1);
	
	//gz
	sprintf(buff, "gz:%.2f", gz);
	LCD_Dis_String(10, 96, (unsigned char*)buff, 000, RGB(255,255,255), 1);
	
	//humi
	sprintf(buff, "湿度:%d", humi);
	LCD_Dis_String(10, 128, (unsigned char*)buff, 000, RGB(255,255,255), 1);
	
	//temp
	sprintf(buff, "温度:%d", temp);
	LCD_Dis_String(10, 160, (unsigned char*)buff, 000, RGB(255,255,255), 1);
	
}

void IB_LCD_Worring(void)
{
	
	if(mq135 > 615)
	{
		LCD_Dis_String(160, 32, (unsigned char*)"有害气体浓度超标", 000, RGB(255,0,0), 1);
		GPIOF->ODR |= 1 << 8;
	}
	else
	{
		LCD_Dis_String(160, 32, (unsigned char*)"正常", 000, RGB(255,255,255), 1);
	}
	
	if(mq2 > 5417)
	{
		LCD_Dis_String(160, 64, (unsigned char*)"甲烷气体浓度超标", 000, RGB(255,0,0), 1);
		GPIOF->ODR |= 1 << 8;
	}
	else
	{
		LCD_Dis_String(160, 64, (unsigned char*)"正常", 000, RGB(255,255 ,255), 1);
	}
	
	if(gz > 89)
	{
		LCD_Dis_String(160, 96, (unsigned char*)"光线过亮", 000, RGB(255,0,0), 1);
	}
	else if(gz < 27)
	{
		LCD_Dis_String(160, 96, (unsigned char*)"光线过暗", 000, RGB(255,0,0), 1);
	}
	else
	{
		LCD_Dis_String(160, 96, (unsigned char*)"光线良好", 000, RGB(255,255,255), 1);
	}
	
	if(humi > 75)
	{
		LCD_Dis_String(160, 128, (unsigned char*)"湿润", 000, RGB(255,0,0), 1);
	}
	else if(gz < 30)
	{
		LCD_Dis_String(160, 128, (unsigned char*)"干燥", 000, RGB(255,0,0), 1);
	}
	else
	{
		LCD_Dis_String(160, 128, (unsigned char*)"适宜", 000, RGB(255,255,255), 1);
	}
	if(temp > 35)
	{
		LCD_Dis_String(160, 160, (unsigned char*)"高温预警", 000, RGB(255,0,0), 1);
	}
	else if(temp < 15)
	{
		LCD_Dis_String(160, 160, (unsigned char*)"温度较低", 000, RGB(255,0,0), 1);
	}
	else
	{
		LCD_Dis_String(160, 160, (unsigned char*)"温度适宜", 000, RGB(255,255,255), 1);
	}
}
 







