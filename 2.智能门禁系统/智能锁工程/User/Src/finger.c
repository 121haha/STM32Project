#include "finger.h"
#include <stdio.h>
#include <string.h>
#include "usart.h"
#include "voice.h"

static volatile u8 g_finger_rx[8];
static volatile u8 g_finger_rx_count;
static volatile u8 g_finger_packet_ready;
volatile u32 finger_rx_count;
/* 串口操作后等待移开手指，避免录入结束立即触发验证。 */
static u8 finger_wait_release;


/* 指纹模块接线：PC13=FING_PWR，PB9=FING_DETECT，PA2=TX，PA3=RX。 */

/**
 * @brief 初始化指纹模块电源、检测输入和 USART2。
 * @param baud USART2 波特率，手册默认值为 115200。
 * @return 无。
 */
void Finger_Init(u32 baud)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    USART_InitTypeDef USART_InitStruct = {0};
    NVIC_InitTypeDef NVIC_InitStruct = {0};

    /* 开启 GPIOA、GPIOB、GPIOC 和 USART2 时钟。 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOC, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);

    /* PC13 控制 FING_PWR。保留原工程的复用推挽配置。 */
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_13;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOC, &GPIO_InitStruct);

    /* PB9 对应 FING_PWR，输出高电平打开指纹模块电源。 */
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOB, &GPIO_InitStruct);
    GPIO_SetBits(GPIOB, GPIO_Pin_9);

    /* PA2 为 USART2_TX，连接指纹模块 RX。 */
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* PA3 为 USART2_RX，连接指纹模块 TX。 */
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_3;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* 手册串口参数：8 位数据、无校验、1 位停止位。 */
    USART_InitStruct.USART_BaudRate = baud;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART2, &USART_InitStruct);

    /* 接收中断只负责缓存字节，完整数据包在主循环中处理。 */
    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);
    NVIC_InitStruct.NVIC_IRQChannel = USART2_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);
    USART_Cmd(USART2, ENABLE);

    /* 指纹模块上电后需要等待内部系统启动完成。 */
    TIM3_ms(300);
}

/* 发送一个字节，等待 USART2 发送数据寄存器空。 */
static void Finger_SendByte(u8 data)
{
    while (USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET);
    USART_SendData(USART2, data);
}

/* 清空上一帧接收状态。 */
static void Finger_ResetRx(void)
{
    g_finger_rx_count = 0;
    g_finger_packet_ready = 0;
}

/**
 * @brief 读取指纹检测输入。
 * @param 无。
 * @return PB9 为高电平返回 1，否则返回 0。
 */
u8 Finger_IsDetected(void)
{
    return (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_13) == Bit_SET) ? 1 : 0;
}

/**
 * @brief 发送手册规定的 7 字节请求包。
 * @param command 指令码，例如 0x51、0x7F、0x71。
 * @param parameter 指令参数，无参数时传 0x00。
 * @return 无。
 */
void Finger_SendCommand(u8 command, u8 parameter)
{
    u8 checksum = (u8)(0x63 + 0x62 + command + parameter);
    Finger_ResetRx();
    Finger_SendByte(0x6C);
    Finger_SendByte(0x63);
    Finger_SendByte(0x62);
    Finger_SendByte(command);
    Finger_SendByte(parameter);
    Finger_SendByte(0x00);
    Finger_SendByte(checksum);
}

/**
 * @brief 等待并校验模块的 8 字节应答包。
 * @param timeout_ms 最大等待时间，单位为毫秒。
 * @return 模块返回码；超时、帧错误和校验错误分别返回内部错误码。
 */
u8 Finger_WaitResponse(u16 timeout_ms)
{
    u8 i;
    u8 checksum = 0;

    /* USART2 接收中断逐字节缓存，主循环只等待整帧完成标志。 */
    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);
    while (timeout_ms-- && !g_finger_packet_ready) TIM3_ms(1);
    if (!g_finger_packet_ready) return FINGER_TIMEOUT;

    /* 校验应答包帧头。 */
    if (g_finger_rx[0] != 0x6C || g_finger_rx[1] != 0x62 || g_finger_rx[2] != 0x63)
        return FINGER_FRAME_ERROR;

    /* 校验从发送地址到保留字节的低 8 位累加和。 */
    for (i = 1; i < 7; i++) checksum = (u8)(checksum + g_finger_rx[i]);
    if (checksum != g_finger_rx[7]) return FINGER_CHECKSUM_ERROR;

    /* 返回应答包中的模块处理结果码。 */
    return g_finger_rx[4];
}
/**
 * @brief 采集指纹图像并提取特征。
 * @param times 采集次数参数，手册允许 0x00 到 0x04。
 * @return 0x00 表示成功，其余为手册返回码。
 */
u8 Finger_CaptureAndExtract(u8 times)
{
    Finger_SendCommand(0x51, times);
    return Finger_WaitResponse(3000);
}

/**
 * @brief 注册一个指纹用户。
 * @param id 用户 ID，范围 1 到 100；传 0 由模块自动分配。
 * @return 0x00 表示成功，其余为手册返回码。
 */
u8 Finger_Enroll(u8 id)
{
    Finger_SendCommand(0x7F, id);
    return Finger_WaitResponse(3000);
}

/**
 * @brief 删除指定 ID 的指纹用户。
 * @param id 要删除的用户 ID，范围 1 到 100。
 * @return 0x00 表示成功，其余为手册返回码。
 */
u8 Finger_Delete(u8 id)
{
    Finger_SendCommand(0x73, id);
    return Finger_WaitResponse(3000);
}

/**
 * @brief 删除模块内全部指纹用户。
 * @param 无。
 * @return 0x00 表示成功，其余为手册返回码。
 */
u8 Finger_DeleteAll(void)
{
    Finger_SendCommand(0x54, 0x00);
    return Finger_WaitResponse(3000);
}

/**
 * @brief 查询当前已注册的指纹数量。
 * @param count 输出参数，用于返回数量；允许传入 NULL。
 * @return 0x00 表示成功，其余为手册返回码。
 */
u8 Finger_GetUserCount(u8 *count)
{
    u8 result;
    Finger_SendCommand(0x55, 0x00);
    result = Finger_WaitResponse(3000);
    if (result == FINGER_OK && count != 0) *count = g_finger_rx[5];
    return result;
}

/**
 * @brief 查询指定 ID 是否已注册。
 * @param id 要查询的用户 ID。
 * @return 0x00 表示已注册，其余为手册返回码。
 */
u8 Finger_CheckId(u8 id)
{
    Finger_SendCommand(0x39, id);
    return Finger_WaitResponse(3000);
}

/**
 * @brief 执行一次指纹 1:N 比对。
 * @param parameter 比对参数，手册规定使用 0x00。
 * @return 0x00 表示比对成功，其余为手册返回码。
 */
u8 Finger_Match(u8 parameter)
{
    Finger_SendCommand(0x71, parameter);
    return Finger_WaitResponse(5000);
}

/**
 * @brief 指纹验证成功后开锁。
 * @param 无。
 * @return 1 表示比对成功并已发出开锁动作，0 表示验证失败。
 */
u8 Finger_UnlockIfMatched(void)
{
    /* 采集或比对失败时播放拒绝语音。 */
    if (Finger_CaptureAndExtract(0x00) != FINGER_OK)
    {
        Voice_Send_Data(0x19);
        return 0;
    }
    if (Finger_Match(0x00) != FINGER_OK)
    {
        Voice_Send_Data(0x19);
        return 0;
    }

    /* 比对成功后开锁，并播放授权成功语音。 */
    LOCK_Open();
    Voice_Send_Data(0x18);
    return 1;
}
/**
 * @brief 按当前指纹库状态执行首次录入或已有指纹比对。
 * @param 无。
 * @return 0x00 表示操作成功，其他值为手册返回码或内部错误码。
 * @note 首次录入需要同一手指连续采集 3 次；已有用户时执行 1:N 比对。
 */
/**
 * @brief 根据指纹库状态执行首次注册或已有指纹比对，并通过 USART1 printf 上报结果。
 * @param 无。
 * @return 0x00 表示注册/比对成功；其他值表示模块返回码或通信错误码。
 */
/**
 * @brief 将一枚新指纹追加到模块，不删除已经保存的用户。
 * @param id 新指纹的用户编号，范围为 1 到 100，且应选择尚未使用的编号。
 * @return 0x00 表示注册成功，其他值为手册返回码或通信错误码。
 * @note 按手册依次用参数 0x00、0x01、0x02 采集同一手指三次，再执行注册。
 */
u8 Finger_AddNew(u8 id)
{
    u8 sample;
    u8 result;

    /* 检查 ID 范围，避免向模块发送无效用户编号。 */
    if (id < 1 || id > 100) return 0x83;

    /* 确认目标 ID 尚未使用，避免覆盖已有指纹用户。 */
    result = Finger_CheckId(id);
    if (result == FINGER_OK)
    {
        printf("FINGER_ID_USED:%u\r\n", (unsigned int)id);
        return 0x93;
    }

    /* 按注册采集序号 0、1、2，逐次采集同一根手指。 */
    for (sample = 0; sample < 3; sample++)
    {
        printf("FINGER_PLACE_%u\r\n", (unsigned int)(sample + 1));
        result = Finger_CaptureAndExtract(sample);
        if (result != FINGER_OK)
        {
            printf("FINGER_CAPTURE_ERROR:0x%02X\r\n", result);
            return result;
        }
    }

    /* 三次特征採集成功后，将该指纹注册到指定 ID。 */
    result = Finger_Enroll(id);
    if (result == FINGER_OK)
        printf("FINGER_ENROLL_OK:ID=%u\r\n", (unsigned int)id);
    else
        printf("FINGER_ENROLL_ERROR:0x%02X\r\n", result);
    return result;
}
u8 Finger_ProcessEnrollOrMatch(void)
{
    u8 count = 0;
    u8 result;
    u8 sample;

    /* 查询模块已保存用户数量；查询失败时上报错误并停止。 */
    result = Finger_GetUserCount(&count);
    if (result != FINGER_OK)
    {
        printf("FINGER_COUNT_ERROR:0x%02X\r\n", result);
        return result;
    }

    if (count == 0)
    {
        /* 首次录入时按手册要求采集同一手指三次。 */
        printf("FINGER_ENROLL_START\r\n");
        for (sample = 0; sample < 3; sample++)
        {
            printf("FINGER_PLACE_%u\r\n", (unsigned int)(sample + 1));
            result = Finger_CaptureAndExtract(sample);
            if (result != FINGER_OK)
            {
                printf("FINGER_CAPTURE_ERROR:0x%02X\r\n", result);
                return result;
            }
        }

        /* ID=0 表示由模块自动分配用户编号。 */
        result = Finger_Enroll(0x00);
        if (result == FINGER_OK)
            printf("FINGER_ENROLL_OK\r\n");
        else
            printf("FINGER_ENROLL_ERROR:0x%02X\r\n", result);
        return result;
    }

    /* 已有用户时采集当前指纹，并与库内用户做 1:N 比对。 */
    printf("FINGER_MATCH_START\r\n");
    result = Finger_CaptureAndExtract(0x00);
    if (result != FINGER_OK)
    {
        printf("FINGER_CAPTURE_ERROR:0x%02X\r\n", result);
        return result;
    }

    result = Finger_Match(0x00);
    if (result == FINGER_OK)
    {
        printf("FINGER_MATCH_OK:ID=%u\r\n", (unsigned int)g_finger_rx[5]);
        LOCK_Open();
        Voice_Send_Data(0x18);
    }
    else if (result == 0x92)
    {
        Voice_Send_Data(0x19);
        printf("FINGER_NO_MATCH\r\n");
    }
    else
    {
        printf("FINGER_MATCH_ERROR:0x%02X\r\n", result);
    }
    return result;
}
/**
 * @brief USART2 接收中断，缓存一帧 8 字节应答。
 * @param 无，硬件中断自动调用。
 * @return 无。
 */
/**
 * @brief 读取 USART1 上位机命令并执行指纹增加、删除、首次录入或比对。
 * @param 无；命令来自 USART1 接收缓冲区。
 * @return 无；执行结果通过 USART1 printf 返回上位机。
 * @note 支持 ADD,ID、DEL,ID、FIRST、MATCH，ID 范围为 1 到 100。
 */
void Finger_ProcessUartCommand(void)
{
    char command[256];
    u16 i;
    u16 length;
    u8 id = 0;
    u8 result;
    u32 primask;

    /* 收到 USART1 空闲帧标志后，临界区复制缓冲区，避免中断同时改写。 */
    if (!usart1_flag) return;
    finger_wait_release = 1;
    primask = __get_PRIMASK();
    __disable_irq();
    length = usart1_frame_len;
    if (length > sizeof(command) - 1) length = sizeof(command) - 1;
    for (i = 0; i < length; i++) command[i] = (char)usart1_buff[i];
    command[length] = '\0';
    usart1_flag = 0;
	usart1_frame_len = 0;
    __set_PRIMASK(primask);

    /* 去除命令末尾的回车、换行和空格。 */
    while (length > 0 && (command[length - 1] == '\r' || command[length - 1] == '\n' || command[length - 1] == ' '))
        command[--length] = '\0';

    /* 空库首次录入仍用 FIRST；已有库时 ADD,ID 追加用户。 */
    if (strcmp(command, "FIRST") == 0)
    {
        result = Finger_ProcessEnrollOrMatch();
        printf("FINGER_RESULT:0x%02X\r\n", result);
        return;
    }

    /* MATCH 命令显式执行已有指纹比对。 */
    if (strcmp(command, "MATCH") == 0)
    {
        result = Finger_UnlockIfMatched() ? FINGER_OK : 0x92;
        printf("FINGER_MATCH_RESULT:0x%02X\r\n", result);
        return;
    }

    /* 解析 ADD,ID 或 DEL,ID，拒绝空 ID、非数字和越界值。 */
    if (strncmp(command, "ADD,", 4) == 0 || strncmp(command, "DEL,", 4) == 0)
    {
        i = 4;
        if (command[i] == '\0')
        {
            printf("ERR:ID_REQUIRED\r\n");
            return;
        }
        while (command[i] >= '0' && command[i] <= '9')
        {
            id = (u8)(id * 10 + (command[i] - '0'));
            i++;
            if (id > 100) break;
        }
        if (command[i] != '\0' || id < 1 || id > 100)
        {
            printf("ERR:ID_RANGE_1_100\r\n");
            return;
        }

        if (command[0] == 'A')
        {
            result = Finger_AddNew(id);
            printf("ADD_RESULT:ID=%u,CODE=0x%02X\r\n", (unsigned int)id, result);
        }
        else
        {
            result = Finger_Delete(id);
            printf("DEL_RESULT:ID=%u,CODE=0x%02X\r\n", (unsigned int)id, result);
        }
        return;
    }

    printf("ERR:UNKNOWN_CMD\r\n");
}
void USART2_IRQHandler(void)
{
	
    u8 data;
    if (USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)
    {
        data = (u8)USART_ReceiveData(USART2);
        /* 统计 USART2 实际收到的字节数，便于判断硬件和中断是否正常。 */
        finger_rx_count++;
		
        if (g_finger_packet_ready) return;
        if (g_finger_rx_count < 8)  g_finger_rx[g_finger_rx_count++] = data;
        if (g_finger_rx_count >= 8) g_finger_packet_ready = 1;
    }
}


/**
 * @brief 主循环检测手指，自动验证并驱动电机开锁。
 * @param 无，每约10毫秒调用一次。
 * @return 无，串口报告结果，验证函数内部播放成功或失败语音。
 */
void Finger_ProcessAuto(void)
{
    static u8 held;
    static u8 release_count;
    u8 success;
    /* 手指持续按住只识别一次，连续移开五次采样才允许再次识别。 */
    if (!Finger_IsDetected())
    {
        if (release_count < 5) release_count++;
        if (release_count >= 5) { held = 0; finger_wait_release = 0; }
        return;
    }
    release_count = 0;
    if (held || finger_wait_release) return;
    TIM3_ms(30); /* 等待触摸稳定后确认电平。 */
    if (!Finger_IsDetected()) return;
    held = 1;
    /* 每次新放置手指刷新无操作计时，持续按住不会反复刷新。 */
    LOCK_NotifyActivity();
    /* 验证函数成功时调用LOCK_Open并播放语音。 */
    success = Finger_UnlockIfMatched();
    printf("FINGER_AUTO_RESULT:%u\r\n", (unsigned int)success);
}
