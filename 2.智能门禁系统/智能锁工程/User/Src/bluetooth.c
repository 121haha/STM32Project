#include "bluetooth.h"



/**
 * @brief 读取蓝牙模块连接状态输入PA8。
 * @param 无。
 * @return PA8为高电平返回1（已连接），低电平返回0（未连接）。
 */
u8 Bluetooth_IsConnected(void)
{
    /* 读取STAT对应GPIO电平，并转换为统一的0/1状态。 */
    return GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_8) == Bit_SET;
}

/**
 * @brief 将PB12/PWRC控制脚拉低，切换到AT配置状态。
 * @param 无。
 * @return 无。
 */
void Bluetooth_EnterATMode(void)
{
    /* PB12输出低电平，按当前接口约定请求模块进入AT配置状态。 */
    GPIO_ResetBits(GPIOB, GPIO_Pin_12);
}

/**
 * @brief 将PB12/PWRC控制脚拉高，恢复正常透传状态。
 * @param 无。
 * @return 无。
 */
void Bluetooth_ExitATMode(void)
{
    /* PB12输出高电平，按当前接口约定恢复透传状态。 */
    GPIO_SetBits(GPIOB, GPIO_Pin_12);
}

/**
 * @brief 初始化蓝牙控制GPIO、USART3和串口接收中断。
 * @param baud USART3波特率，必须与蓝牙模块当前波特率相同。
 * @return 无。
 */
void Bluetooth_Init(u32 baud)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    USART_InitTypeDef USART_InitStruct = {0};
    NVIC_InitTypeDef NVIC_InitStruct = {0};

    /* 开启PA、PB GPIO时钟和USART3外设时钟。 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);

    /* PB12配置为推挽输出，默认拉高以保持模块透传工作。 */
    GPIO_SetBits(GPIOB, GPIO_Pin_12);
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* PA8配置为浮空输入，用于读取模块连接状态。 */
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_8;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* 配置USART3发送脚PB10为复用推挽输出。 */
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* 配置USART3接收脚PB11为浮空输入。 */
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* 配置8位数据、无校验、1停止位的全双工串口。 */
    USART_InitStruct.USART_BaudRate = baud;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART3, &USART_InitStruct);

    /* 接收中断只缓存字节，完整命令留给主循环处理。 */
    USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);
    NVIC_InitStruct.NVIC_IRQChannel = USART3_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    /* 所有引脚、串口和中断均配置完成后使能USART3。 */
    USART_Cmd(USART3, ENABLE);
}

/**
 * @brief USART3接收中断服务函数，按换行符组装一条命令。
 * @param 无；由硬件中断向量自动调用。
 * @return 无。
 */
void USART3_IRQHandler(void)
{
    char ch;

    if (USART_GetITStatus(USART3, USART_IT_RXNE) != RESET)
    {
        /* 读取接收数据寄存器，取出刚收到的字符。 */
        ch = (char)USART_ReceiveData(USART3);
        /* 统一为小写，使手机发送 OPEN/CLOSE 时也无需换行。 */
        if (ch >= 'A' && ch <= 'Z') ch = (char)(ch - 'A' + 'a');

        /* 主循环未处理上一条命令时，暂不覆盖该命令缓冲区。 */
        if (command_ready) return;

        /* 忽略CR，使用LF作为一条命令的结束标志。 */
        if (ch == '\r') return;
        if (ch == '\n')
        {
            /* 用字符串结束符封口，并通知主循环有完整命令。 */
            rx_buffer[rx_index] = '\0';
            command_ready = 1;
        }
        else if (rx_index < BT_BUFFER_SIZE - 1)
        {
            /* 缓冲区未满时保存字符，并移动写入位置。 */
            rx_buffer[rx_index++] = ch;

            
            if ((rx_index == 4 && rx_buffer[0] == 'o' && rx_buffer[1] == 'p' && rx_buffer[2] == 'e' && rx_buffer[3] == 'n') ||
                (rx_index == 5 && rx_buffer[0] == 'c' && rx_buffer[1] == 'l' && rx_buffer[2] == 'o' && rx_buffer[3] == 's' && rx_buffer[4] == 'e'))
            {
                rx_buffer[rx_index] = '\0';
                command_ready = 1;
            }
        }
        else
        {
            /* 命令超长时设置错误标志并重置索引，避免写出缓冲区。 */
            rx_overflow = 1;
            rx_index = 0;
        }
    }
}

/**
 * @brief 通过USART3逐字节发送以空字符结尾的字符串。
 * @param text 待发送字符串指针；传入空指针时直接返回。
 * @return 无。
 */
void Bluetooth_SendString(const char *text)
{
    if (text == 0) return;

    while (*text)
    {
        /* 等待发送数据寄存器空闲后写入下一个字符。 */
        while (USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET);
        USART_SendData(USART3, (u8)*text++);
    }

    /* 等待最后一个字符真正发送完成后再返回。 */
    while (USART_GetFlagStatus(USART3, USART_FLAG_TC) == RESET);
}

/**
 * @brief 从接收缓冲区取出完整命令，并执行开锁或锁门操作。
 * @param 无；命令由USART3接收中断写入内部缓冲区。
 * @return 无。
 * @note 手机发送open或close命令并以换行符结束；仅连接后处理命令。
 */
void Bluetooth_Process(void)
{
    char command[BT_BUFFER_SIZE];
    u8 i;
    u8 ready;
    u8 overflow;
    u32 primask = __get_PRIMASK();

    /* 临时屏蔽中断，避免复制接收缓冲区时被串口中断改写。 */
    __disable_irq();
    ready = command_ready;
    overflow = rx_overflow;
    if (ready)
    {
        /* 将已接收的完整命令复制到主循环的局部缓冲区。 */
        for (i = 0; i < BT_BUFFER_SIZE; i++)
        {
            command[i] = rx_buffer[i];
            if (command[i] == '\0') break;
        }
        command[BT_BUFFER_SIZE - 1] = '\0';

        /* 清除完成标志和索引，以便中断接收下一条命令。 */
        command_ready = 0;
        rx_index = 0;
    }
    rx_overflow = 0;

    /* 恢复进入临界区之前的中断状态。 */
    __set_PRIMASK(primask);

    /* 对超长命令反馈错误；没有完整命令时本轮结束。 */
    if (overflow) Bluetooth_SendString("ERR:CMD_TOO_LONG\r\n");
    if (!ready) return;

    /* 未连接时不接受手机门锁控制命令。 */
    if (!Bluetooth_IsConnected())
    {
        Bluetooth_SendString("ERR:NOT_CONNECTED\r\n");
        return;
    }

    /* 识别开锁命令，执行门锁接口并回复处理结果。 */
    if (strcmp(command, "open") == 0 || strcmp(command, "OPEN") == 0)
    { 
		Bluetooth_SendString("OPEN_OK\r\n");
        LOCK_Open();
		Voice_Send_Data(0x18);
       
    }
    /* 识别锁门命令，执行门锁接口并回复处理结果。 */
    else if (strcmp(command, "close") == 0 || strcmp(command, "CLOSE") == 0)
    {
        LOCK_Close();
        Bluetooth_SendString("CLOSE_OK\r\n");
    }
    /* 其他字符串不执行门锁动作，返回未知命令提示。 */
    else
    {
       Bluetooth_SendString("ERR:UNKNOWN_CMD\r\n");
    }
}
