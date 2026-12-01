#include "rfid.h"
#include "door_motor.h"

/* 初始化 RC522 的 CS 和 RST。CS 高电平表示当前不访问 RC522。 */
/* 函数：RC522_SPI_Init
 * 作用：初始化 RC522 的片选 CS 和复位 RST 引脚。
 * 参数：无。
 * 返回值：无。
 * 说明：初始化结束后 CS、RST 都保持高电平。
 */
void RC522_SPI_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    RC522_CS_H();
    RC522_RST_H();
}

/* RST 低电平有效：拉低后芯片复位，拉高后释放复位并等待启动。 */
/* 函数：RC522_Reset
 * 作用：对 RC522 执行一次硬件复位。
 * 参数：无。
 * 返回值：无。
 * 说明：RST 低电平有效，复位结束后保持高电平。
 */
void RC522_Reset(void)
{
    RC522_RST_L();
    TIM3_ms(2);
    RC522_RST_H();
    TIM3_ms(50);
}

/* 写一个 RC522 寄存器。RC522 的寄存器访问通过 SPI 完成。 */
/* 函数：RC522_WriteReg
 * 作用：向 RC522 的指定寄存器写入一个字节。
 * 参数：reg 为寄存器地址，value 为要写入的数据。
 * 返回值：无。
 */
void RC522_WriteReg(u8 reg, u8 value)
{
    SPI2_SetRC522Mode();
    RC522_CS_L();

    /* 写地址：寄存器地址左移一位，最高位和最低位均为0。 */
    SPI_Read_Write_Byte((u8)((reg << 1) & 0x7E));
    SPI_Read_Write_Byte(value);

    /* 等待最后一位真正发完，再拉高 CS 结束一帧。 */
    while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_BSY) == SET);
    RC522_CS_H();
}

/* 读一个 RC522 寄存器。发送第二个空字节是为了产生接收时钟。 */
/* 函数：RC522_ReadReg
 * 作用：读取 RC522 指定寄存器中的一个字节。
 * 参数：reg 为寄存器地址。
 * 返回值：返回读取到的寄存器数据。
 */
u8 RC522_ReadReg(u8 reg)
{
    u8 value;

    SPI2_SetRC522Mode();
    RC522_CS_L();

    /* 读地址与写地址相同，但最高位置1表示读取。 */
    SPI_Read_Write_Byte((u8)(((reg << 1) & 0x7E) | 0x80));
    value = SPI_Read_Write_Byte(0x00);

    while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_BSY) == SET);
    RC522_CS_H();
    return value;
}

/* 函数：RC522_ReadVersion
 * 作用：读取版本寄存器，检查 STM32 与 RC522 的 SPI 通信。
 * 参数：无。
 * 返回值：RC522 芯片版本号，常见为 0x91 或 0x92。
 */
u8 RC522_ReadVersion(void)
{
    return RC522_ReadReg(RC522_VersionReg);
}

/* 设置寄存器中的某些位，其他位保持原值。 */
/* 函数：RC522_SetBitMask
 * 作用：将寄存器中 mask 指定的位全部置1。
 * 参数：reg 为寄存器地址，mask 为要置1的位。
 * 返回值：无。
 */
void RC522_SetBitMask(u8 reg, u8 mask)
{
    RC522_WriteReg(reg, RC522_ReadReg(reg) | mask);
}

/* 清除寄存器中的某些位，其他位保持原值。 */
/* 函数：RC522_ClearBitMask
 * 作用：将寄存器中 mask 指定的位全部清0。
 * 参数：reg 为寄存器地址，mask 为要清0的位。
 * 返回值：无。
 */
void RC522_ClearBitMask(u8 reg, u8 mask)
{
    RC522_WriteReg(reg, RC522_ReadReg(reg) & (u8)~mask);
}

/* 打开天线驱动。TX1/TX2 对应的两个天线驱动位都必须置1。 */
/* 函数：RC522_AntennaOn
 * 作用：打开 RC522 的 TX1、TX2 天线驱动。
 * 参数：无。
 * 返回值：无。
 */
void RC522_AntennaOn(void)
{
    u8 value = RC522_ReadReg(RC522_TxControlReg);

    if ((value & 0x03) != 0x03)
    {
        RC522_WriteReg(RC522_TxControlReg, value | 0x03);
    }
}

/* 函数：RC522_AntennaOff
 * 作用：关闭 RC522 的 TX1、TX2 天线驱动。
 * 参数：无。
 * 返回值：无。
 */
void RC522_AntennaOff(void)
{
    RC522_ClearBitMask(RC522_TxControlReg, 0x03);
}

/* 初始化 RC522 的定时器、发送器、CRC 和天线。 */
/* 函数：RC522_Init
 * 作用：完成 RC522 的复位、定时器、发送器、CRC 和天线初始化。
 * 参数：无。
 * 返回值：无。
 */
void RC522_Init(void)
{
    RC522_SPI_Init();
    RC522_Reset();

    /* 修改：硬件复位后补充软复位，与参考工程保持一致。 */
    RC522_WriteReg(RC522_CommandReg, RC522_CMD_SOFTRESET);
    TIM3_ms(50);

    /* 定时器配置：用于限制一次卡片通信的等待时间。 */
    RC522_WriteReg(RC522_TModeReg, 0x8D);
    RC522_WriteReg(RC522_TPrescalerReg, 0x3E);
    RC522_WriteReg(RC522_TReloadLReg, 30);
    RC522_WriteReg(RC522_TReloadHReg, 0);

    /* 打开发送器的 100% ASK 调制。 */
    RC522_WriteReg(RC522_TxASKReg, 0x40);

    /* 设置 CRC 初始值和通信模式。 */
    RC522_WriteReg(RC522_ModeReg, 0x3D);

    /* 修改：设置接收增益为48dB，与参考工程一致，便于对照读卡效果。 */
    RC522_WriteReg(RC522_RFCfgReg, 0x70);

    /* 只置位天线使能位，保留寄存器中的其他配置。 */
    RC522_AntennaOn();
}

/*
 * RC522 通用收发流程：
 * 1. 清空 FIFO；2. 写入发送数据；3. 启动 TRANSCEIVE；
 * 4. 等待命令结束；5. 检查错误；6. 读取 FIFO 返回数据。
 */
/* 函数：RC522_Transceive
 * 作用：执行一次 RC522 与射频卡之间的完整收发。
 * 参数：send_data 为发送缓冲区；send_length 为发送字节数；
 *        receive_data 为接收缓冲区；receive_capacity 为缓冲区容量；receive_length 输出实际长度。
 * 返回值：RC522_STATUS_OK、RC522_STATUS_ERROR 或 RC522_STATUS_TIMEOUT。
 */
u8 RC522_Transceive(u8 *send_data, u8 send_length,
                    u8 *receive_data, u8 receive_capacity, u8 *receive_length)
{
    u8 i;
    u8 irq;
    u8 error;
    u8 fifo_length;

    /* 修改：失败时长度为0；检查参数，防止FIFO数据写出缓冲区。 */
    if (receive_length == 0)
        return RC522_STATUS_ERROR;
    *receive_length = 0;
    if (send_data == 0 || receive_data == 0 || send_length == 0 ||
        send_length > 64 || receive_capacity == 0)
        return RC522_STATUS_ERROR;

    RC522_WriteReg(RC522_CommandReg, RC522_CMD_IDLE);
    RC522_WriteReg(RC522_FIFOLevelReg, 0x80);
    RC522_WriteReg(RC522_ComIrqReg, 0x7F);

    for (i = 0; i < send_length; i++)
    {
        RC522_WriteReg(RC522_FIFODataReg, send_data[i]);
    }

    RC522_WriteReg(RC522_CommandReg, RC522_CMD_TRANSCEIVE);
    RC522_SetBitMask(RC522_BitFramingReg, 0x80);

    /* 等待完成或超时，避免无卡时程序永久卡住。 */
    for (i = 0; i < 100; i++)
    {
        irq = RC522_ReadReg(RC522_ComIrqReg);
        /* 修改：同时等待接收、空闲、错误或定时器超时，避免忽略TimerIRq。 */
        if (irq & 0x33)
        {
            break;
        }
        TIM3_ms(1);
    }

    RC522_ClearBitMask(RC522_BitFramingReg, 0x80);

    /* 修改：停止收发以便下次重试；不清IRQ，保留给主循环打印诊断。 */
    RC522_WriteReg(RC522_CommandReg, RC522_CMD_IDLE);

    if (i >= 100)
    {
        return RC522_STATUS_TIMEOUT;
    }

    error = RC522_ReadReg(RC522_ErrorReg);
    if ((irq & 0x02) || (error & 0x1B))
    {
        return RC522_STATUS_ERROR;
    }

    /* 修改：无接收完成标志且定时器到期，明确返回超时。 */
    if ((irq & 0x01) && !(irq & 0x20))
        return RC522_STATUS_TIMEOUT;

    if (!(irq & 0x20))
        return RC522_STATUS_ERROR;

    fifo_length = RC522_ReadReg(RC522_FIFOLevelReg) & 0x7F;
    /* 修改：按调用方真实容量检查，ATQA只有2字节，防冲突缓冲区只有5字节。 */
    if (fifo_length == 0 || fifo_length > receive_capacity)
    {
        return RC522_STATUS_ERROR;
    }

    for (i = 0; i < fifo_length; i++)
    {
        receive_data[i] = RC522_ReadReg(RC522_FIFODataReg);
    }

    *receive_length = fifo_length;
    return RC522_STATUS_OK;
}

/* 发送 REQA，询问天线范围内是否存在 ISO14443A 卡片。 */
/* 函数：RC522_Request
 * 作用：发送 REQA 寻卡命令，检测附近是否存在 ISO14443A 卡片。
 * 参数：request 为寻卡命令，buffer 保存卡片返回的 ATQA 数据。
 * 返回值：成功、错误或超时状态。
 */
u8 RC522_Request(u8 request, u8 *buffer)
{
    u8 send_data[1];
    u8 receive_length;
    u8 status;

    /* REQA 只有7个有效位。 */
    RC522_WriteReg(RC522_BitFramingReg, 0x07);
    send_data[0] = request;

    status = RC522_Transceive(send_data, 1, buffer, 2, &receive_length);
    /* 修改：恢复整字节模式，并将超时状态原样传给上层。 */
    RC522_WriteReg(RC522_BitFramingReg, 0x00);
    if (status != RC522_STATUS_OK)
        return status;

    /* 卡片对 REQA 的 ATQA 应答为2字节。 */
    return (receive_length == 2) ? RC522_STATUS_OK : RC522_STATUS_ERROR;
}

/* 防冲突：读取卡片 UID 和 UID 校验字节。 */
/* 函数：RC522_Anticoll
 * 作用：执行防冲突，读取卡片 UID 并校验 BCC。
 * 参数：uid 为输出参数，保存 UID 和 UID 长度。
 * 返回值：成功或错误状态。
 */
u8 RC522_Anticoll(RC522_UID *uid)
{
    u8 send_data[2] = {RC522_PICC_ANTICOLL, 0x20};
    u8 receive_data[5];
    u8 receive_length;
    u8 status;
    u8 i;
    u8 checksum = 0;

    RC522_WriteReg(RC522_BitFramingReg, 0x00);

    /* 修改：传入真实接收容量，防冲突超时也不能改成普通错误。 */
    status = RC522_Transceive(send_data, 2, receive_data, sizeof(receive_data), &receive_length);
    if (status != RC522_STATUS_OK)
        return status;

    if (receive_length != 5)
    {
        return RC522_STATUS_ERROR;
    }

    for (i = 0; i < 4; i++)
    {
        uid->uid[i] = receive_data[i];
        checksum ^= receive_data[i];
    }

    if (checksum != receive_data[4])
    {
        return RC522_STATUS_ERROR;
    }

    uid->length = 4;
    return RC522_STATUS_OK;
}

/* 一次完成寻卡和 UID 读取。 */
/* 函数：RC522_ReadUID
 * 作用：依次执行寻卡和防冲突，完成一次 UID 读取。
 * 参数：uid 为输出参数，保存读取到的 UID。
 * 返回值：成功或错误状态。
 */
u8 RC522_ReadUID(RC522_UID *uid)
{
    u8 atqa[2];
    u8 status;

    /* 修改：先清除旧UID有效长度，失败时不能继续使用上一次卡号。 */
    if (uid == 0)
        return RC522_STATUS_ERROR;
    uid->length = 0;

    /* 修改：每轮寻卡前先关闭射频场10ms，使卡片掉电，清除上一轮协议状态。
     * 再开启射频场并等待5ms，让卡片重新上电后响应REQA。
     * 用于验证卡片持续放置时UID与超时交替的问题；不等同于完整的选卡/休眠流程。
     */
    RC522_AntennaOff();
    TIM3_ms(10);
    RC522_AntennaOn();
    TIM3_ms(5);

    status = RC522_Request(RC522_PICC_REQIDL, atqa);
    /* 修改：原样返回寻卡状态，让main正确区分TIMEOUT和ERROR。 */
    if (status != RC522_STATUS_OK)
        return status;

    return RC522_Anticoll(uid);
}

/* 新增：固定授权卡号；后续录卡功能可替换此处的数据来源。 */
static const u8 authorized_uid[4] = {0xED, 0x08, 0x4F, 0x05};

/* 新增：只判断卡号，匹配返回1，否则返回0，不操作电机或语音。 */
u8 RC522_CheckCard(const RC522_UID *uid)
{
    u8 i;
    if (uid == 0 || uid->length != sizeof(authorized_uid))
        return 0;
    for (i = 0; i < sizeof(authorized_uid); i++)
        if (uid->uid[i] != authorized_uid[i])
            return 0;
    return 1;
}

/* 修改：读卡并验证。只有新出现的授权卡返回1，供主循环接入电机。
 * 同一卡持续放置只处理一次；连续三次无卡后才允许再次触发。
 * 无卡超时不播报拒绝，读卡错误也不能当作授权成功。
 */
u8 Card_Cmp(void)
{
    static u8 card_present = 0;
    static u8 absent_count = 0;
    static RC522_UID last_uid;
    RC522_UID uid;
    u8 status;
    u8 same_card;
    u8 i;

    status = RC522_ReadUID(&uid);
    if (status != RC522_STATUS_OK)
    {
        if (status == RC522_STATUS_TIMEOUT)
        {
            if (absent_count < 3) absent_count++;
            if (absent_count >= 3) card_present = 0;
        }
        else
        {
            absent_count = 0;
            printf("RFID ERROR\r\n");
        }
        return 0;
    }

    absent_count = 0;
    same_card = card_present && last_uid.length == uid.length;
    for (i = 0; i < uid.length; i++)
        if (last_uid.uid[i] != uid.uid[i]) same_card = 0;
    if (same_card) return 0;
    /* 新增：只有新出现的卡算一次操作，持续放卡不延长开门时间。 */
    LOCK_NotifyActivity();
    last_uid = uid;
    card_present = 1;

    if (RC522_CheckCard(&uid))
    {
        printf("RFID AUTHORIZED\r\n");
        Voice_Send_Data(0x18);
        return 1;
    }
    printf("RFID DENIED\r\n");
    Voice_Send_Data(0x19);
    return 0;
}
