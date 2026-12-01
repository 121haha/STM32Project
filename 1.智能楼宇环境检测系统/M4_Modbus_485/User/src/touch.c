#include "touch.h"

/*****************************************
函数功能：触摸屏初始化
硬件接口：
MOSI--输出   ----PF11
SCLK--输出   ----PB0
CS----输出   ----PC13

PEN---输入   ----PB1   ----低电平有效
MISO--输入   ----PB2
*****************************************/
void TouchInit(void)
{
	RCC->AHB1ENR |= 1<<1 | 1<<2 | 1<<5;  //开启B/C/F时钟
	//PB0
	GPIOB->MODER &= ~(0x03 << 0*2);  //清零
	GPIOB->MODER |= 1<< 0*2;    //输出
	//PC13
	GPIOC->MODER &= ~(0x03 << 13*2);  //清零
	GPIOC->MODER |= 1<< 13*2;    //输出
	//PF11
	GPIOF->MODER &= ~(0x03 << 11*2);  //清零
	GPIOF->MODER |= 1<< 11*2;    //输出

	//PB1  PB2
	GPIOB->MODER &= ~(0x03 << 1*2);  //清零
	GPIOB->MODER &= ~(0x03 << 2*2);  //清零
	
	GPIOC->ODR |= 1<<13 ;  //片选信号初始状态为高电平
	
	GPIOB->ODR &= ~(1<<0) ;  //时钟信号初始状态为低电平
}


/******************发送命令函数***************************/
u16 Send_Common(u8 common)
{
	u8 i;
	u16 data = 0;
	GPIOC->ODR &= ~(1<<13);  //拉低片选
	for(i = 0 ; i < 8 ; i++)
	{
		GPIOB->ODR &= ~(1<<0) ;   //时钟线拉低
		if(common & 0x80 ) //判断最高位是0还是1
		{ 
			GPIOF->ODR |= 1<<11;  //数据线拉高
		}
		else
		{
			GPIOF->ODR &= ~(1<<11);  //数据线拉低
		}
		Time6_us(1);
		GPIOB->ODR |= (1<<0) ;   //时钟线拉高
		Time6_us(1);
		common <<= 1;   //101 00000
	}
	//产生一个空闲脉冲
	GPIOB->ODR &= ~(1<<0) ;   //时钟线拉低
	Time6_us(1);
	GPIOB->ODR |= (1<<0) ;   //时钟线拉高
	Time6_us(1);
		
	for(i= 0 ; i < 12 ; i++)  //adc的结果为12位---数据右对齐
	{//1
		data <<= 1;   //第一次是空移 0000 0000
		GPIOB->ODR &= ~(1<<0) ;   //时钟线拉低
		Time6_us(1);
		GPIOB->ODR |= (1<<0) ;   //时钟线拉高
		if(GPIOB->IDR & 1<< 2)  //判断接收到的数据是否是1
		{
			data |= 1;  //0 000  1010
		}
		Time6_us(1);
	}

	//产生一个空闲脉冲
	GPIOB->ODR &= ~(1<<0) ;   //时钟线拉低
	Time6_us(1);
	GPIOB->ODR |= (1<<0) ;   //时钟线拉高
	Time6_us(1);
	GPIOC->ODR |= (1<<13);  //拉高片选
	return data;
}

/*************************************
函数功能：获取XY轴坐标值
函数返回值：XY轴值
************************************/
TOUCH_XY Get_XY(void)
{
	u8 i,k ;
	TOUCH_XY touch_xy;
	u16 buff[10];
	u32 sum = 0;

	for(i = 0 ; i < 10 ;i++)
	{
		buff[i] = Send_Common(0xD0);   //发送测量X轴坐标指令
		sum += buff[i];
	}
	touch_xy.x = sum/10;//获取X周坐标
	memset(buff,0,sizeof(buff));//数组清零
	sum = 0;
	for(i = 0 ; i < 10 ;i++)
	{
		buff[i] = Send_Common(0x90);   //发送测量Y轴坐标指令
		sum += buff[i];
	}
	touch_xy.y = sum/10;
	
	return touch_xy;
}

TOUCH_GS touch_gs;
/*******************************************
函数功能：触摸屏校准函数
*******************************************/
void Touch_Jiaozhun(void)
{
	TOUCH_XY touch[4];
	float f1,f2,f3;
START_TOUCH:
	//画第一个点
	TP_draw_adjust_point(20,20,0xf800);  //画十字
	while((GPIOB->IDR & 1<<1))
	{
		//等待触摸屏按下
	}
	touch[0] = Get_XY();   //获取XY轴坐标
	while(!(GPIOB->IDR & 1<<1))
	{
		//等待触摸屏松开
	}
	TP_draw_adjust_point(20,20,63422);   //清屏
	
	//画第二个点
	TP_draw_adjust_point(220,20,0xf800);  //画十字
	while((GPIOB->IDR & 1<<1))
	{
		//等待触摸屏按下
	}
	touch[1] = Get_XY();   //获取XY轴坐标
	while(!(GPIOB->IDR & 1<<1))
	{
		//等待触摸屏松开
	}
	TP_draw_adjust_point(220,20,63422);   //清屏	
	
	//画第三个点
	TP_draw_adjust_point(20,300,0xf800);  //画十字
	while((GPIOB->IDR & 1<<1))
	{
		//等待触摸屏按下
	}
	touch[2] = Get_XY();   //获取XY轴坐标
	while(!(GPIOB->IDR & 1<<1))
	{
		//等待触摸屏松开
	}
	TP_draw_adjust_point(20,300,63422);   //清屏	
	
	//画第4个点
	TP_draw_adjust_point(220,300,0xf800);  //画十字
	while((GPIOB->IDR & 1<<1))
	{
		//等待触摸屏按下
	}
	touch[3] = Get_XY();   //获取XY轴坐标
	while(!(GPIOB->IDR & 1<<1))
	{
		//等待触摸屏松开
	}
	TP_draw_adjust_point(220,300,63422);   //清屏
	
	
	
	//校准 1-2 3-4  320.0
	f1 = (touch[1].x - touch[0].x ) * (touch[1].x - touch[0].x );
	f2 = (touch[3].x - touch[2].x ) * (touch[3].x - touch[2].x );
	if(f1/f2 >1.5 || f1 / f2 <0.5)
	{
		goto START_TOUCH;
	}
	
	//校准 1-3 2-4
	f1 = (touch[2].y - touch[0].y) * (touch[2].y - touch[0].y );
	f2 = (touch[3].y - touch[1].y) * (touch[3].y - touch[1].y );
	if(f1/f2 >1.5 || f1 / f2 <0.5)
	{
		goto START_TOUCH;
	}
		
	
	//触摸屏：x2:触摸屏的x轴最大值  x1触摸屏x轴的最小值
	//计算X轴的偏移量和比例系数   LCD:X2表示X轴最大的值  X1表示X轴最小的值
	touch_gs.kx = (220-20.0)/(touch[3].x - touch[0].x );//KX =(X2-X1)/(x2-x1)
	touch_gs.bx = 20 - touch_gs.kx *touch[0].x ;//bx = X1-kx*x1;
	
	//计算Y轴的偏移量和比例系数
	touch_gs.ky = (300-20.0)/(touch[3].y - touch[0].y );//KY =  (Y2-Y1)/(y2-y1)
	touch_gs.by = 20 - touch_gs.ky *touch[0].y ;//by = Y1-ky*y1;		

	printf("%f     %f\r\n",touch_gs.kx,touch_gs.ky);
	printf("%d     %d\r\n",touch_gs.bx,touch_gs.by);
}
/***********************************
函数功能：获取LCD屏坐标  y = kx+b
************************************/
TOUCH_XY Touch_Lcd()
{
	TOUCH_XY touch_new,touch_val;
//	touch_gs.kx = 0.101112;
//	touch_gs.bx = -99;
//	touch_gs.ky = 0.084337;
//	touch_gs.by = -15;
	
	touch_new = Get_XY(); //获取到触摸屏的XY轴坐标值
	touch_val.x = touch_gs.kx *touch_new.x +touch_gs.bx ;  //LCD屏坐标
	touch_val.y = touch_gs.ky * touch_new.y + touch_gs.by ;   //LCD屏坐标
	return touch_val;
}


/********************************/
TOUCH_XY Touch_Scan()
{
	static u8 flag = 1;   
	TOUCH_XY touch_val1 = {0xffff,0xffff};
	if((!(GPIOB->IDR & 1<<1)))
	{
		Time6_us(1);
		if(!(GPIOB->IDR & 1<<1))
		{
			touch_val1 = Touch_Lcd();
		}
	}
	return touch_val1;
}
