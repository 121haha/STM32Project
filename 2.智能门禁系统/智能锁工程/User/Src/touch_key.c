#include "touch_key.h"

static u8 buf[2];

//buf[0]接收Key1-8数值；buf[1]接收Key9-16数值
void IIC_Recv_CapKey(void)
{
    IIC_Start();
    IIC_Send_Data(BS8116_WR_ADDR);   //写地址：设置寄存器
	if(IIC_Get_ACK()) goto read_fail;
    IIC_Send_Data(REG_KEYSTATUS0);    //指定要读0x08寄存器
	if(IIC_Get_ACK()) goto read_fail;

    IIC_Start();                    //重复起始，重点！
    IIC_Send_Data(BS8116_RD_ADDR);   //切换为读模式
	if(IIC_Get_ACK()) goto read_fail;

    buf[0] = IIC_Read_Data(1);       //读第一个字节，ACK继续读
    buf[1] = IIC_Read_Data(0);       //读第二个字节，NACK结束
	
	read_fail:
			IIC_Stop();
}

u8 Get_Key(void)
{
    static u8 key_last = 0xFF; // 保存上一次按键状态
    u8 key_now;

    if(buf[0]==0x01) key_now = '1';
    else if(buf[0]==0x02) key_now = '2';
    else if(buf[0]==0x04) key_now = '3';
    else if(buf[0]==0x08) key_now = '4';
    else if(buf[0]==0x10) key_now = '5';
    else if(buf[0]==0x20) key_now = '6';
    else if(buf[0]==0x40) key_now = '7';
    else if(buf[0]==0x80) key_now = '8';
    else if(buf[1]==0x01) key_now = '9';
    else if(buf[1]==0x02) key_now = '*';    //删除输入的按键
    else if(buf[1]==0x04) key_now = '0';
    else if(buf[1]==0x08) key_now = '#';    //确认密码
    else key_now = 0xFF;

    //边沿：上一次无按键，现在有按键按下瞬间，返回字符
    if(key_last == 0xFF && key_now != 0xFF)
    {
        key_last = key_now;
        return key_now;
    }
    // 松开的时候更新状态
    if(key_now == 0xFF)
    {
        key_last = 0xFF;
    }
    return 0xFF;
}
