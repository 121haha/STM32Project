#include "eeprom.h"

/*************************************************************************
函数功能： AT24CXX写字节操作函数 
函数参数：
	Dev_Adder：芯片器件地址       --- 向谁写---向E2PROM写，E2PROM的地址是0xa0
	Wor_Adder：芯片内部存储地址   --- 写在哪里--写在2k里面的哪个位置
	Data：     需要存储的字节数据 --- 写什么
***************************************************************************/
void AT24CXX_Write_Byte(u8 Dev_Adder,u8 Wor_Adder,u8 Data)
{
	IIC_Start();                   //1.开始信号---起始信号
	IIC_Send_Data(Dev_Adder);      //2.器件地址 + 写---写是低电平---1010 0000---0xa0
	if( IIC_Get_ACK() == 1)        //3.检测应答，如果不应答，则停止数据传输
	{//检查应答或非应答，要是没有应答，就不写了--回复高电平1，就不往下走了，直到给我应答信号0
		goto WR_End;
	}
	//若收到应答，则发送写到哪个位置
	IIC_Send_Data( Wor_Adder );    //4.写芯片内部寄存器地址
	if( IIC_Get_ACK() == 1)        //5.检测应答
	{
	//同样检查应答
		goto WR_End;
	} 
	IIC_Send_Data( Data );         //5.写要存储的数据----现在的代码是往主控芯片当中写的，发送给E2PROM
	if( IIC_Get_ACK() == 1)        //6.检测应答
	{
		goto WR_End;
	}  
WR_End:
	IIC_Stop();                    //停止信号 停止数据传输
	TIM3_ms(5);//写周期是5ms，每写一个周期要延时5ms，保证数据能够写进去
}

/************************** AT24CXX读字节操作函数 **************************
参数：
Dev_Adder：芯片器件地址       --- 向谁读---0xa0
Wor_Adder：芯片内部存储地址   --- 读哪里返回}值：读取到的字节数据
****************************************************************************/
u8 AT24CXX_Read_Byte(u8 Dev_Adder, u8 Wor_Adder)
{
	u8 Data;
	
	IIC_Start();                      //1.开始信号
	IIC_Send_Data(Dev_Adder);         //2.器件地址 + 写---写的设备地址是0x0a，写的时候最后一个位是低电平
	if( IIC_Get_ACK() == 1)           //3.检测应答，如果不应答，则停止数据传输
	{
		goto WR_End;
	}
	IIC_Send_Data( Wor_Adder );       //4.写内部子地址--字节地址----从哪里写或者是从哪里读
	if( IIC_Get_ACK() == 1)           //5.检测应答，如果不应答，则停止数据传输
	{
		goto WR_End;
	}
/************* 以上为伪写，指定从哪里读数据 
				为什么要进行伪写？？不知道，芯片厂商规定的，人家时序图怎么来的，我们怎么写
	*************/
	//开始真正的写或者是读
	IIC_Start();                      //重写起始信号，改变读写控制位
	//0xa0----0xa1   1010 0000  | 0000 0001---1010 0001
	IIC_Send_Data( Dev_Adder | 0x01 ); 
	//0xa0: 1010 0000
	//|		0000 0001
	//==	1010 0001----0xa1
	/*
	器件地址 + 读----写的时候是1010 0100；读数据的时候是1010 0101读
	Dev_Adder可以进行宏定义一下，直接或上0x01，只改变最后一个位
	*/
	if( IIC_Get_ACK() == 1)           //检测应答，如果不应答，则停止数据传输
	{
		goto WR_End;
	}  
	//开始读数据
	Data = IIC_Read_Data(0);         //读指定位置数据，发送一个非应答----所以要参数传参为0，参数是0，发送非应答
WR_End:
	IIC_Stop();                      //停止数据传输
	
	return Data;                     //将读到的数据返回
}

/********************************************************************* 
函数功能：AT24Cxx页写函数 
函数参数：
	Dev_adder：设备地址(4+3+1)  --- 向谁写
	Wor_adder：工作地址         --- 写在哪里
	Data：     内容             --- 写什么
	Length：   数据数量         --- 写多少 
**********************************************************************/
void AT24Cxx_Buffer_Write(u8 Dev_adder,u8 Wor_adder, u8* Data, u8 Length)
{
	
	IIC_Start();
	IIC_Send_Data(Dev_adder);         //芯片器件地址
	if( IIC_Get_ACK() )                //检测应答信号 0:有应答，1:没有应答
	{
		goto WR_End;
	}
	
	IIC_Send_Data(Wor_adder );    //发送内部地址
	if( IIC_Get_ACK() )               //检测应答信号 0:有应答，1:没有应答
	{
		goto WR_End;
	}
	//每写一个，数据减一个
	while(Length--)                   
	{
		IIC_Send_Data(*Data);       //发送字节数据
		//每次发送一个字节，检查一下ACK
		if( IIC_Get_ACK() )
		{
			goto WR_End;
		}
		Data++;                       //指针变化，dtat偏移
	}
WR_End:
	IIC_Stop();
	TIM3_ms(5);	
}
/*
在OLED屏的时候，像素大小比如说是204*160，假设一个汉字是16个位，
那么横着就能放240/16个整数个数据，那么我一旦超过了这个数据的个数，是直接覆盖还是另起一行
横着X轴，超过之后的现象是不一样的，这个东西是硬件决定的，不是代码决定的，
可以字节去尝试
*/
/*在这一页当中，一共是16个字节，如果说一旦写超了，怎么？？？？覆盖
那如果说，写完一页之后想让他把自己到另外一页去写，不覆盖怎么办，那我们就要自己去写一个函数，
让他自动跳转到下一页
*/
/*********************************************************************
函数功能 ：AT24Cxx跨页写函数 
函数参数：
	Dev_adder：设备地址(4+3+1)  --- 向谁写
	Wor_adder：工作地址         --- 写在哪里05----只要不是00
	Data：     内容             --- 写什么
	Length：   数据数量         --- 写多少  15
**********************************************************************/
void AT24Cxx_Page_Write(u8 Dev_adder,u8 Wor_adder, u8 * Data, u8 Length)
{
	/*写的时候两种情况：1.写9个字节，从第0个字节开始写，就只有一页或者是不足一页
				2.从第0个字节开始写，写8个字节，剩下的字节写到第二页当中去，自动换到下一页，代码实现
				3.从第五个字节开始写，写4个字节，剩下的字节写到下一页当中去*/
	u8 num_of_page = 0, num_of_single = 0, addr = 0, count = 0;
	
	addr           = Wor_adder%8;  //从哪个位置开始写     
	//写入地址是开始页的第几位 Wor_adder   5   addr  5--从05开始写，05是第一页的第六个数据
	
	//从这个位置开始写，这一页最多还能写多少个
	count          = 8 - addr;            //在开始页要写入的个数count 11
	
	//数据写多少个页---要写多少页
	num_of_page    = Length / 8;          //要写入的页数  0
	
	//不足一页的字数还有多少
	num_of_single  = Length % 8;          //不足一页的个数 15

    if(addr == 0)             //写入地址是页的开始----从第一页开始写，分为两种情况，数据不足一页或者是超过一页的数据
    {
        if(num_of_page == 0) //数据不足以写满一页 
        {
            AT24Cxx_Buffer_Write(Dev_adder, Wor_adder, Data, num_of_single); //写少于一页的数据
        }
        else                  //数据大于等于一页---跨页
        {
            while(num_of_page)//要写入的页数--判断要写多少页
            {
               AT24Cxx_Buffer_Write(Dev_adder, Wor_adder, Data, 8);       //写一页的数据
                Wor_adder += 8;                                           //地址跨过16个字节--整16进行偏移，一页是16个字节
                Data      += 8;                                           //写入的数据也跨过16个字节
                num_of_page--;                                             //页数减-，写两页，循环里边
            }
						
            if(num_of_single != 0) //剩余数据小于一页---剩下不足一页的数据
            {
                AT24Cxx_Buffer_Write(Dev_adder, Wor_adder,Data, num_of_single); //写少于一页的数据
            }
        }
    }
    else                                //写入地址不是页的开始  
    {
        if(num_of_page == 0&&(count >= num_of_single))            //数据小于一页
			//num_of_page == 0:不足一页
		//count >= num_of_single:保证能写的数据比需要跨页的数据大一点；可删掉
        {
            AT24Cxx_Buffer_Write(Dev_adder, Wor_adder, Data, num_of_single); //写少于一页的数据
        }
        else                            //数据大于等于一页
        {
			//要看一下，写完上一页还剩多少个字节
            Length       -= count;
            num_of_page   = Length / 8; //重新计算要写入的页数
            num_of_single = Length % 8; //重新计算不足一页的个数
            if(count != 0)
            {
                AT24Cxx_Buffer_Write(Dev_adder, Wor_adder, Data, count);    //将开始的空间写满一页
                Wor_adder += count;//偏移到下一页
                Data += count;
            }
            while(num_of_page--) //要写入的页数
            {
				//看第二页要不要写满
                AT24Cxx_Buffer_Write(Dev_adder, Wor_adder, Data, 8); //写一页的数据
                Wor_adder += 8;         //地址跨过16个字节
                Data += 8;              //写入的数据也跨过16个字节
            }
            if(num_of_single != 0)//剩余数据小于一页
            {
                AT24Cxx_Buffer_Write(Dev_adder, Wor_adder, Data, num_of_single); //写少于一页的数据
            }
        }
    }
}

/**********************************************************************
函数功能：AT24C02连续读函数 -----不需要考虑跨页---顺序读
函数功能：
	Dev_adder：设备地址(4+3+1)  --- 向谁读
	Wor_adder：工作地址         --- 在哪里读
	*rec：     读取的数据的保存变量
	Length：   读取数据数量     --- 读多少
**********************************************************************/
void AT24Cxx_Continuous_Read(u8 Dev_adder,u8 Wor_adder,u8 *rec, u8 Length)
{
	IIC_Start();
	IIC_Send_Data(Dev_adder);
	if( IIC_Get_ACK() )
	{
		goto WR_End;
	}
	IIC_Send_Data(Wor_adder);
	if( IIC_Get_ACK() )
	{
		goto WR_End;
	}
/************* 以上为伪写-----指定从哪里读数据 *************/
	
	IIC_Start();
	IIC_Send_Data(Dev_adder | 0x01);//0xa1
	if( IIC_Get_ACK() )
	{
		goto WR_End;
	}
	
	while(Length)
	{
		/* 最后一个字节发送非应答信号 */
		if(Length == 1)
		{
			*rec = IIC_Read_Data(0);
		}
		/* 每读一个字节发送一个应答信号 */
		else
		{
			*rec =IIC_Read_Data(1);
		}
		rec++;          //指针变化
		Length--;       //数据长度递减
	}
WR_End:
	IIC_Stop();
}
