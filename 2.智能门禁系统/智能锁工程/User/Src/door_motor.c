#include "door_motor.h"
#include "timer.h"
#include "stdio.h"

/* 新增：独立1ms计时，不占用TIM3，语音/读卡延时期间仍可停止电机。 */
static volatile u32 lock_ms;
static volatile u32 motor_start_ms;
static volatile u8 motor_running;
static u32 last_activity_ms;
static u8 door_unlocked; /* 软件命令状态，不代表门磁或锁舌到位反馈。 */
static u8 initialized;

void SysTick_Handler(void)
{
    lock_ms++;
    if (motor_running && (u32)(lock_ms - motor_start_ms) >= LOCK_MOTOR_RUN_MS)
    {
        /* L9110S两输入均低，停止驱动，避免持续堵转。中断不延时、不播报。 */
        GPIO_ResetBits(GPIOA, GPIO_Pin_4 | GPIO_Pin_5);
        motor_running = 0;
    }
}

/* 设置方向前先停止，原子更新，避免停止中断与启动操作竞争。 */
static void LOCK_Drive(u8 opening)
{
    u32 primask = __get_PRIMASK();
    u8 PA4_high = opening ? LOCK_OPEN_PA4_HIGH : !LOCK_OPEN_PA4_HIGH;
    __disable_irq();
    GPIO_ResetBits(GPIOA, GPIO_Pin_4 | GPIO_Pin_5);
    GPIO_SetBits(GPIOA, PA4_high ? GPIO_Pin_4 : GPIO_Pin_5);
    motor_start_ms = lock_ms;
    motor_running = 1;
    __set_PRIMASK(primask);
}

void LOCK_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    /* 修改：上电先停止，不再持续输出某一方向。 */
//    GPIO_ResetBits(GPIOA, GPIO_Pin_4 | GPIO_Pin_5);
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStruct);
    lock_ms = 0;
    motor_running = 0;
    door_unlocked = 0;
    SystemCoreClockUpdate();
    initialized = (SysTick_Config(SystemCoreClock / 1000UL) == 0);
    /* 上电执行一次正转锁门，达到配置时长后自动停止。 */
    if (initialized) LOCK_Close();
}

void LOCK_Open(void)
{
    if (!initialized) return;
    /* 认证成功后反转开门；再次认证只重新计算30秒，不重复驱动电机。 */
    if (!door_unlocked) LOCK_Drive(1);
    door_unlocked = 1;
    last_activity_ms = lock_ms;
}

void LOCK_Close(void)
{
    if (!initialized) return;
    /* 自动锁门时正转：PA4低、PA5高。 */
    LOCK_Drive(0);
    door_unlocked = 0;
}

/* 按键或新刷卡算操作；无卡轮询和卡片持续放置不重置计时。 */
void LOCK_NotifyActivity(void)
{
    if (initialized && door_unlocked) last_activity_ms = lock_ms;
}

/* 主循环持续调用，使用真实毫秒差，循环执行速度不影响计时。 */
void LOCK_Process(void)
{
    if (initialized && door_unlocked &&
        (u32)(lock_ms - last_activity_ms) >= LOCK_IDLE_TIMEOUT_MS)
        LOCK_Close();
}

/* 提供给低功耗管理逻辑查询门锁状态。 */
u8 LOCK_IsLocked(void)
{
    return (u8)(door_unlocked == 0);
}
