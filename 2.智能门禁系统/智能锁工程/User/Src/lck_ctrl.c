#include "lck_ctrl.h"

/* 门铃状态：按下确认后锁存，释放后才能再次播放。 */
#include "rtc.h"
static u8 bell_held;

/**
 * @brief 检测 PA0 低电平门铃按键，消抖后播放一次门铃，不直接开锁。
 * @param 无。
 * @return 无。
 */
static void LCK_ProcessDoorbell(void)
{
    /* 松开按键解除锁存，避免长按反复响铃。 */
    if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0) != Bit_RESET)
    {
        bell_held = 0;
        return;
    }
    if (bell_held) return;

    /* 用 20ms 消抖代替原 Key_Scan 中的 1 秒阻塞。 */
    TIM3_ms(20);
    if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0) != Bit_RESET) return;
    bell_held = 1;
    LOCK_NotifyActivity();
    Voice_Send_Data(0x1E); /* 资料语音表：叮咚门铃声。 */
    printf("DOORBELL\r\n");
}

/**
 * @brief 初始化所有门锁外设及认证模块，上电执行原有锁门动作。
 * @param 无。
 * @return 无。
 */
void LCK_CTRL_Init(void)
{
    /* 先准备延时、串口、语音和显示，供后续初始化使用。 */
    TIM3_Init();
    RTC_LowPowerInit();
    LED_Init();
    USART1_Init(115200);
    KEY_Init();
    Voice_Init();
    IIC_Pin_Init();
    OLED_Init();

    /* 保留各模块现有初始化接口和接线，电机使用独立 SysTick 计时。 */
    RC522_Init();
    Password_Init();
    LOCK_Init();
    Bluetooth_Init(115200);
    Finger_Init(115200);
    bell_held = 0;
}

/**
 * @brief 主循环统一处理门铃、密码、RFID、指纹、蓝牙和30秒自动锁门。
 * @param 无；主函数循环调用本函数。
 * @return 无。
 */
void LCK_CTRL_Process(void)
{
    /* 优先检查上次操作后的自动锁门期限。 */
    LOCK_Process();
    LCK_ProcessDoorbell();

    /* 电容键盘更新密码状态，只有日常密码验证成功才产生开锁请求。 */
    IIC_Recv_CapKey();
    Password_ProcessKey();
    if (Password_TakeUnlockRequest())
    {
        LOCK_Open();
        Voice_Send_Data(0x18);
        printf("PASSWORD AUTHORIZED\r\n");
    }

    /* 授权卡返回成功后驱动电机；RFID 模块内部处理卡片去重与语音。 */
    if (Card_Cmp()) LOCK_Open();

    /* 保留上位机指纹增删指令，同时支持蓝牙及手指触摸自动开锁。 */
    Finger_ProcessUartCommand();
    Bluetooth_Process();
    Finger_ProcessAuto();

    /* 阻塞式模块处理完成后再次检查期限，不在空轮询中刷新操作时间。 */
    LOCK_Process();
    if (LOCK_IsLocked())
    {
        /* 上锁待机时等待 SysTick/串口中断，唤醒后继续轮询各输入模块。 */
        RTC_EnterIdleSleep();
    }
    else
    {
        /* 门处于开启状态时继续正常处理，保持自动锁门计时与传感器轮询。 */
        TIM3_ms(10);
    }
}
