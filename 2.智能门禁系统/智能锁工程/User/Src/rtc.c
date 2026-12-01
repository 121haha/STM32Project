#include "rtc.h"

/**
 * @brief 初始化低功耗管理。
 * @param 无。
 * @return 无。
 */
void RTC_LowPowerInit(void)
{
    /* 清除 SLEEPDEEP，明确选择 Sleep 而不是 Stop/Standby。 */
    SCB->SCR &= ~SCB_SCR_SLEEPDEEP_Msk;
}

/**
 * @brief 让 CPU 在主循环空闲时等待中断。
 * @param 无。
 * @return 无。
 */
void RTC_EnterIdleSleep(void)
{
    /* WFI 保留 SRAM、外设寄存器和 SysTick，任意已使能中断均可唤醒。 */
    __WFI();
}
