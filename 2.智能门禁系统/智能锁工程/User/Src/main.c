#include "stm32f10x.h"
#include "lck_ctrl.h"
#include "gpio.h"
#include "usart.h"
#include "timer.h"
#include "voice.h"
#include "oled.h"
#include "iic.h"
#include "touch_key.h"
#include "password.h"
#include "rfid.h"
#include "door_motor.h"
#include "bluetooth.h"
#include "finger.h"
#include "lck_ctrl.h"


int main(void)
{
    LCK_CTRL_Init();
    while (1)
    {
        LCK_CTRL_Process();
    }
}
