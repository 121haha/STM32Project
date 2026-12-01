#include "gpio.h"


/*
硬件连接：
LED1 --- PF6 ---- 低电平点亮LED灯，高电平LED灯熄灭 ---- 推挽输出
LED2 --- PF9 ---- 低电平点亮LED灯，高电平LED灯熄灭 ---- 推挽输出
LED3 --- PF10 ---- 低电平点亮LED灯，高电平LED灯熄灭 ---- 推挽输出
LED4 --- PC0 ---- 低电平点亮LED灯，高电平LED灯熄灭 ---- 推挽输出
*/
/********************* LED初始化函数 ***************************/
void Led_Init(void)
{
	/* 使能GPIO端口时钟 */
	RCC->AHB1ENR |= 1 << 2;            //使能GPIOC端口时钟
	RCC->AHB1ENR |= 1 << 5;            //使能GPIOF端口时钟
	
	/* 设置GPI端口工作模式 */
	/* LED1(PF6) */
	GPIOF->MODER &= ~(3 << (6 * 2));   //把MODER寄存器第12、13位清零
	GPIOF->MODER |= 1 << (6 * 2);      //通用输出功能
	GPIOF->OTYPER &= ~(1 << 6);        //推挽输出
	GPIOF->OSPEEDR &= ~(3 << (6 * 2)); //把OSPEEDR寄存器第12、13位清零
	GPIOF->OSPEEDR |= 2 << (6 * 2);    //输出速度50M
	/* LED2(PF9) */
	GPIOF->MODER &= ~(3 << (9 * 2));   //把MODER寄存器第18、19位清零
	GPIOF->MODER |= 1 << (9 * 2);      //通用输出功能
	GPIOF->OTYPER &= ~(1 << 9);        //推挽输出
	GPIOF->OSPEEDR &= ~(3 << (9 * 2)); //把OSPEEDR寄存器第18、19位清零
	GPIOF->OSPEEDR |= 2 << (9 * 2);    //输出速度50M
	/* LED3(PF10) */
	GPIOF->MODER &= ~(3 << (10 * 2));   //把MODER寄存器第20、21位清零
	GPIOF->MODER |= 1 << (10 * 2);      //通用输出功能
	GPIOF->OTYPER &= ~(1 << 10);        //推挽输出
	GPIOF->OSPEEDR &= ~(3 << (10 * 2)); //把OSPEEDR寄存器第20、21位清零
	GPIOF->OSPEEDR |= 2 << (10 * 2);    //输出速度50M
	/* LED4(PC0) */
	GPIOC->MODER &= ~(3 << (0 * 2));    //把MODER寄存器的0、1位清零
	GPIOC->MODER |= 1 << (0 * 2);       //设置为通用输出模式
	GPIOC->OTYPER &= ~(1 << 0);         //推挽输出类型
	GPIOC->OSPEEDR &= ~(3 << (0 * 2));  //把OSPEEDR寄存器的0、1位清零
	GPIOC->OSPEEDR |= 2 << (0 * 2);     //输出速度50MHz
	GPIOC->PUPDR &= ~(3 << (0 * 2));    //不需要上/下拉功能
	
	/* 设置GPIO端口初始化输出 */
	GPIOF->ODR |= 1 << 6;               //GPIOF.6初始化输出状态为高电平
	GPIOF->ODR |= 1 << 9;               //GPIOF.9初始化输出状态为高电平
	GPIOF->ODR |= 1 << 10;              //GPIOF.10初始化输出状态为高电平
	GPIOC->ODR |= 1 << 0;               //GPIOC.0初始化输出状态为高电平
}

/*
硬件连接
BEEP --- PF8 ---- 高电平蜂鸣器响，低电平蜂鸣器不响 --- 推挽输出
*/
/********************* 蜂鸣器初始化函数 ************************/
void Beep_Init(void)
{
	/* 使能GPIO端口时钟 */
	RCC->AHB1ENR |= 1 << 5;            //使能GPIO端口时钟
	
	/* 设置GPI端口工作模式 */
	GPIOF->MODER &= ~(3 << (8 * 2));   //把MODER寄存器第16、17位清零
	GPIOF->MODER |= 1 << (8 * 2);      //通用输出功能
	GPIOF->OTYPER &= ~(1 << 8);        //推挽输出
	GPIOF->OSPEEDR &= ~(3 << (8 * 2)); //把OSPEEDR寄存器第16、17位清零
	GPIOF->OSPEEDR |= 2 << (8 * 2);    //输出速度50M
	
	/* 初始化输出状态 */
	GPIOF->ODR &= ~(1 << 8);           //初始化输出状态为低电平
}


/*
硬件连接
KEY1 --- PA0 ---- 按下按键接收到高电平 --- 下拉输入
KEY2 --- PE2 ---- 按下按键接收到低电平 --- 上拉输入
KEY3 --- PE3 ---- 按下按键接收到低电平 --- 上拉输入
KEY4 --- PE4 ---- 按下按键接收到低电平 --- 上拉输入
*/
/********************* 按键初始化函数 ************************/
void Key_Init(void)
{
	/* 使能GPIO端口时钟 */
	RCC->AHB1ENR |= 1 << 0;        //使能GPIOA时钟
	RCC->AHB1ENR |= 1 << 4;        //使能GPIOE时钟
	
	/* 设置GPI端口工作模式 */
	/* KEY1(PA0) */
	GPIOA->MODER &= ~(3 << (0 * 2));  //输入功能
	GPIOA->PUPDR &= ~(3 << (2 * 2));  //把PUPDR寄存器第0、1位清零
	GPIOA->PUPDR |= 2 << (0 * 2);     //下拉输入
	/* KEY2(PE2) */
	GPIOE->MODER &= ~(3 << (2 * 2));  //输入功能
	GPIOE->PUPDR &= ~(3 << (2 * 2));  //把PUPDR寄存器第4、5位清零
	GPIOE->PUPDR |= 1 << (2 * 2);     //上拉输入
	/* KEY3(PE3) */
	GPIOE->MODER &= ~(3 << (3 * 2));  //输入功能
	GPIOE->PUPDR &= ~(3 << (3 * 2));  //把PUPDR寄存器第6、7位清零
	GPIOE->PUPDR |= 1 << (3 * 2);     //上拉输入
	/* KEY4(PE4) */
	GPIOE->MODER &= ~(3 << (4 * 2));  //输入功能
	GPIOE->PUPDR &= ~(3 << (4 * 2));  //把PUPDR寄存器第9、9位清零
	GPIOE->PUPDR |= 1 << (4 * 2);     //上拉输入
}

/********************* 按键扫描函数 ***************************
返回值：返回有效的按键值
判断对比消抖和非阻塞方式实现按键操作
***************************************************************/
u8 Key_Scan(void)
{
	u8 Key_Val = No_KEY;                        //有效按键状态值保存变量
	static u8 Key_1, Key_2, Key_3, Time = 0;    //每次按键值保存变量以及扫描次数
	static u8 Key_sta = 1;                      //按键状态标志：1：按键已经释放，0：按键没有释放
	
	/* 按键值传递，避免新按键值覆盖之前的按键值 */
	Key_3 = Key_2;
	Key_2 = Key_1;
	/* 扫描次数递增 */
	Time++;
	
	/*
	按键检测条件：按键已经释放,并且4个按键有其中1个被操作
	*/
	if((Key_sta == 1) && ( (GPIOA->IDR & (1 << 0)) || (!(GPIOE->IDR & (1 << 2)))
		|| (!(GPIOE->IDR & (1 << 3))) || (!(GPIOE->IDR & (1 << 4))) )) 
	{
		/* 判断具体操作哪个按键 */
		if( GPIOA->IDR & (1 << 0) )           //判断第一个按键是否按下
		{
			Key_1 = KEY1;                     //保存按键状态值
		}
		else if( (!(GPIOE->IDR & (1 << 2))) ) //判断第二个按键是否按下
		{
			Key_1 = KEY2;                     //保存按键状态值
		}
		else if( (!(GPIOE->IDR & (1 << 3))) ) //判断第三个按键是否按下
		{
			Key_1 = KEY3;                     //保存按键状态值
		}
		else if( (!(GPIOE->IDR & (1 << 4))) ) //判断第四个按键是否按下
		{
			Key_1 = KEY4;                     //保存按键状态值
		}
		if( Time >= 3 )                                 //判断读取次数是否达到3次
		{
			Time = 0;                                   //读取次数清零
			if( (Key_1 == Key_2) && (Key_1 == Key_3) )  //判断3次读取的按键状态值是否相同
			{
				Key_Val = Key_1;                        //保存有效按键值
				Key_sta = 0;                            //按键没有释放
			}
		}
	}
	/*
	按键释放条件：4个按键都没有被操作
	*/
	else if( (!(GPIOA->IDR & (1 << 0))) && (GPIOE->IDR & (1 << 2)) && 
		     (GPIOE->IDR & (1 << 3)) && (GPIOE->IDR & (1 << 4)) )
	{
		Key_sta = 1;                            //按键已经释放
		Time = 0;                               //读取次数清零
	}
	return Key_Val;                             //返回有效按键值     
}



















