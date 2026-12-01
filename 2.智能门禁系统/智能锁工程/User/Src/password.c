/* password.c：首次设密、验证密码和修改密码流程 */
#include "password.h"
#include "door_motor.h"
/* 修改：私有状态放在.c中，避免每个包含头文件的模块生成独立副本。 */
static PasswordState password_state = PWD_STATE_ERROR;
static char saved_password[PASSWORD_MAX_LEN + 1];
static char pending_password[PASSWORD_MAX_LEN + 1];
static char input_password[PASSWORD_MAX_LEN + 1];
static u8 input_length;
static u8 password_ready = 0;
static u8 unlock_request = 0;

/* 新增：仅接受4~8位数字，并与已加载的有效密码比较。 */
u8 Password_Check(const char *password)
{
    u8 i;
    if (password == 0 || !password_ready) return 0;
    for (i = 0; i <= PASSWORD_MAX_LEN; i++)
    {
        if (password[i] == '\0') break;
        if (password[i] < '0' || password[i] > '9') return 0;
    }
    if (i < PASSWORD_MIN_LEN || i > PASSWORD_MAX_LEN) return 0;
    return strcmp(password, saved_password) == 0;
}

/* 新增：读取后清零，防止主循环因同一次密码成功反复启动电机。 */
u8 Password_TakeUnlockRequest(void)
{
    u8 result = unlock_request;
    unlock_request = 0;
    return result;
}

/*
 * 从 EEPROM 读取密码。
 *
 * 返回值：
 * PASSWORD_LOAD_OK：读取到有效密码
 * PASSWORD_LOAD_EMPTY：EEPROM 未写入过密码
 * PASSWORD_LOAD_ERROR：密码长度不合法或数据异常
 */
static u8 Password_LoadFromEEPROM(char *password)
{
    u8 length = 0;

    /* 读取长度字节 */
    AT24Cxx_Continuous_Read(
        EEPROM_READ_ADDR,
        EEPROM_PASSWORD_LENGTH_ADDR,
        &length,
        1
    );

    /* AT24C02 擦除后的内容通常为 0xFF，视为尚未设密码 */
    if(length == 0xFF)
		return PASSWORD_LOAD_EMPTY;

    /* 长度不在允许范围内，不能当作首次使用 */
    if(length < PASSWORD_MIN_LEN || length > PASSWORD_MAX_LEN)
        return PASSWORD_LOAD_ERROR;

    /* 按长度读取密码字符 */
    AT24Cxx_Continuous_Read(
        EEPROM_READ_ADDR,
        EEPROM_PASSWORD_DATA_ADDR,
        (u8 *)password,
        length
    );
    /* 修改：加载密码不显示明文，避免未终止字符串被显示函数读取。 */
    /* 把 EEPROM 中的字符组成 C 字符串 */
    password[length] = '\0';

    /* 简单检查 EEPROM 中读出的内容是否全部为数字 */
    for(u8 i = 0; i < length; i++)
    {
        if(password[i] < '0' || password[i] > '9')
            return PASSWORD_LOAD_ERROR;
    }

    return PASSWORD_LOAD_OK;
}

/*
 * 将新密码写入 EEPROM。
 *
 * 每次只写一个字节，避免连续写入时跨越 AT24C02 页边界。
 * 先把长度字节写成 0（无效标记），再写密码，最后写入真实长度。
 */
static u8 Password_SaveToEEPROM(const char *password, u8 length)
{
    u8 invalid_length = 0;
    u8 i;

    char verify_password[PASSWORD_MAX_LEN + 1] = {0};

    /* 先标记记录无效，避免写入中断时误认成完整密码 */
    AT24Cxx_Buffer_Write(
        EEPROM_WRITE_ADDR,
        EEPROM_PASSWORD_LENGTH_ADDR,
        &invalid_length,
        1
    );

    /* 逐字节写入密码数据 */
    for(i = 0; i < length; i++)
    {
        AT24Cxx_Buffer_Write(
            EEPROM_WRITE_ADDR,
            EEPROM_PASSWORD_DATA_ADDR + i,
            (u8 *)&password[i],
            1
        );
    }

    /* 最后写长度，表示密码记录写完 */
    AT24Cxx_Buffer_Write(
        EEPROM_WRITE_ADDR,
        EEPROM_PASSWORD_LENGTH_ADDR,
        &length,
        1
    );

    /*
		因此通过重新读取并比较内容确认是否写入成功。
    */
    /* 修改：回读成功且长度、内容一致才允许启用新密码。 */
    if(Password_LoadFromEEPROM(verify_password) != PASSWORD_LOAD_OK)
        return 0;

    if(strlen(verify_password) != length)
        return 0;

    if(strcmp(verify_password, password) != 0)
        return 0;
    return 1;
}

/* 清空当前输入缓存以及 OLED 密码显示区域 */
static void Password_ClearInput(void)
{
    input_length = 0;
    memset(input_password, 0, sizeof(input_password));
    OLED_Clear(0, 2, 127, 3);
}

/* 显示一行英文提示，避免依赖未确认的中文字库内容 */
static void Password_ShowMessage(const char *message)
{
    OLED_Clear(0, 0, 127, 1);
    OLED_Dis_String(0, 0, (const unsigned char *)message);
}

/* 清空输入后显示提示并播报对应语音 */
static void Password_Prompt(const char *message, u8 voice_code)
{
    Password_ClearInput();
    Password_ShowMessage(message);
    Voice_Send_Data(voice_code);
}

/* 上电初始化：读取 EEPROM，决定进入首次设置还是日常验证 */
void Password_Init(void)
{
    u8 result;

    Password_ClearInput();

    /* 修改：初始化先撤销授权状态，读取到有效密码后才启用验证。 */
    password_ready = 0;
    unlock_request = 0;
    memset(saved_password, 0, sizeof(saved_password));
    result = Password_LoadFromEEPROM(saved_password);

    if(result == PASSWORD_LOAD_EMPTY)
    {
        /* 没有设置过密码，要求首次输入开门密码 */
        password_state = PWD_STATE_FIRST_SET;
        Password_Prompt("设置开门密码", VOICE_SET_DOOR_PASSWORD);
    }
    else if(result == PASSWORD_LOAD_OK)
    {
        /* 已有密码，进入日常验证模式 */
        password_ready = 1;
        password_state = PWD_STATE_NORMAL;
        Password_Prompt("请输入密码", VOICE_ENTER_PASSWORD);
    }
    else
    {
        /* EEPROM 数据异常时停止密码操作，不误当作首次设置 */
        password_state = PWD_STATE_ERROR;
        Password_ShowMessage("存储器错误");
        Voice_Send_Data(VOICE_VERIFY_FAILED);
    }
}

/* 接收一个数字键，追加到输入缓冲区并显示 */
static void Password_AddDigit(u8 key)
{
    if(input_length >= PASSWORD_MAX_LEN)
        return;

    input_password[input_length] = (char)key;
    input_length++;
    input_password[input_length] = '\0';

    /* 每个 ASCII 字符占 8 列，按输入顺序显示 */
    OLED_8x16_Ascii_Disp(
        2,
        (input_length - 1) * 8,
        (char)key
    );

    /* 播报按键音 */
    Voice_Send_Data(VOICE_KEY_TONE);
}

/* 确认当前输入：根据流程状态执行不同操作 */
static void Password_Confirm(void)
{
    if(input_length < PASSWORD_MIN_LEN)
    {
        Password_ShowMessage("密码四至八位");
        Voice_Send_Data(VOICE_VERIFY_FAILED);
        Password_ClearInput();
        return;
    }

    switch(password_state)
    {
        case PWD_STATE_FIRST_SET:
            /* 暂存首次输入，等待用户再次输入确认 */
            strcpy(pending_password, input_password);
            password_state = PWD_STATE_FIRST_CONFIRM;
            Password_Prompt("请重输新密码", VOICE_CONFIRM_NEW);
            break;

        case PWD_STATE_FIRST_CONFIRM:
            /* 两次输入不同，重新开始首次设置 */
            if(strcmp(input_password, pending_password) != 0)
            {
                memset(pending_password, 0, sizeof(pending_password));
                password_state = PWD_STATE_FIRST_SET;
                Password_Prompt("两次密码不一致", VOICE_PASSWORD_MISMATCH);
                break;
            }

            /* 两次输入一致，写入 EEPROM */
            /* 修改：存储校验失败时不更新有效密码，也不报告成功。 */
            if (!Password_SaveToEEPROM(pending_password, input_length))
            {
                Password_ShowMessage("存储器错误");
                Voice_Send_Data(VOICE_VERIFY_FAILED);
                Password_ClearInput();
                break;
            }

            strcpy(saved_password, pending_password);
            memset(pending_password, 0, sizeof(pending_password));
            password_ready = 1;
        password_state = PWD_STATE_NORMAL;
            Password_ClearInput();
            Password_ShowMessage("设置成功");
            Voice_Send_Data(VOICE_OPERATION_SUCCESS);
            break;

        case PWD_STATE_NORMAL:
            /* 日常输入密码，与 EEPROM 中保存的密码比较 */
            if(Password_Check(input_password))
            {
                Password_ShowMessage("密码正确");
                Voice_Send_Data(VOICE_HOME);

                /* 新增：只有日常开门密码成功才产生一次开锁请求。 */
                unlock_request = 1;
            }
            else
            {
                Password_ShowMessage("密码错误");
                Voice_Send_Data(VOICE_VERIFY_FAILED);
				
            }
            Password_ClearInput();
            break;

        case PWD_STATE_OLD_PASSWORD:
            /* 修改密码前先验证旧密码 */
            if(Password_Check(input_password))
            {
                password_state = PWD_STATE_NEW_PASSWORD;
                Password_Prompt("请输入新密码", VOICE_ENTER_NEW_PASSWORD);
            }
            else
            {
                password_ready = 1;
        password_state = PWD_STATE_NORMAL;
                Password_Prompt("旧密码错误", VOICE_VERIFY_FAILED);
            }
            break;

        case PWD_STATE_NEW_PASSWORD:
            /* 暂存新密码，要求再次输入 */
            strcpy(pending_password, input_password);
            password_state = PWD_STATE_NEW_CONFIRM;
            Password_Prompt("请重输新密码", VOICE_CONFIRM_NEW);
            break;

        case PWD_STATE_NEW_CONFIRM:
            /* 两次新密码不同，重新输入新密码 */
            if(strcmp(input_password, pending_password) != 0)
            {
                memset(pending_password, 0, sizeof(pending_password));
                password_state = PWD_STATE_NEW_PASSWORD;
                Password_Prompt("两次密码不一致", VOICE_PASSWORD_MISMATCH);
                break;
            }

            /* 两次新密码一致，写入 EEPROM 并更新 RAM 密码 */
            /* 修改：存储校验失败时不更新有效密码，也不报告成功。 */
            if (!Password_SaveToEEPROM(pending_password, input_length))
            {
                Password_ShowMessage("存储器错误");
                Voice_Send_Data(VOICE_VERIFY_FAILED);
                Password_ClearInput();
                break;
            }
            strcpy(saved_password, pending_password);
            memset(pending_password, 0, sizeof(pending_password));

            password_ready = 1;
        password_state = PWD_STATE_NORMAL;
            Password_ClearInput();
            Password_ShowMessage("修改成功");
            Voice_Send_Data(VOICE_OPERATION_SUCCESS);
            break;

        default:
            break;
    }

    /* 提交处理结束后清理临时输入 */
    memset(input_password, 0, sizeof(input_password));
    input_length = 0;
}

/* 每检测到一个按键事件时调用一次 */
void Password_ProcessKey(void)
{
	u8 key = Get_Key();
    /* 新增：实际按键事件重置开锁后的无操作计时。 */
    if (key != 0xFF) LOCK_NotifyActivity();
    if(password_state == PWD_STATE_ERROR || key == 0xFF)
        return;

    /* 数字键：追加显示并播放按键音 */
    if(key >= '0' && key <= '9')
    {
        Password_AddDigit(key);
        return;
    }

    /*
     * * 键：
     * 日常模式下输入区为空时，启动修改密码流程；
     * 其他状态下清空本次输入。
     */
    if(key == '*')
    {
        if(password_state == PWD_STATE_NORMAL && input_length == 0)
        {
            password_state = PWD_STATE_OLD_PASSWORD;
            Password_Prompt("请输入旧密码", VOICE_ENTER_PASSWORD);
        }
        else
        {
            Password_ClearInput();
        }
        return;
    }

    /* # 键：提交本阶段输入 */
    if(key == '#')
    {
        Password_Confirm();
    }
}

void AT24C02_Clear(void)
{
    u16 addr;
    u8 data[8];

    for (u8 i = 0; i < 8; i++)
        data[i] = 0xFF;

    // 保留地址0，只清除地址1~7
    AT24Cxx_Page_Write(EEPROM_WRITE_ADDR, 1, data, 7);
    TIM3_ms(10);

    // 从完整页边界开始清除
    for (addr = 8; addr < 256; addr += 8)
    {
        AT24Cxx_Page_Write(EEPROM_WRITE_ADDR, (u8)addr, data, 8);
        TIM3_ms(10);
    }
}
