/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-03     IP155       the first version
 */
#include "ko.h"

#include <rtdevice.h>
#include "TM74HC_Ctrl.h"
#include "user_modbus.h"


#define SYS_RUN_PIN     GET_PIN(A, 3)   // 高有效



void Set_KO(uint8_t KOx)
{
    // sys_run
    if(KO1_NO == KOx)
    {
        rt_pin_write(SYS_RUN_PIN, PIN_HIGH);
    }
    else if (KO2_NO == KOx)
    {
        User_GPIO_Set(SYS_FAULT, 1);
    }
}

rt_err_t KO_GPIO_Init(void)
{
    rt_pin_mode(SYS_RUN_PIN, PIN_MODE_OUTPUT);

    rt_pin_write(SYS_RUN_PIN, PIN_LOW);

    return RT_EOK;
}

// 无应用的开出
void Set_KO_N(uint8_t KOx, uint8_t Val)
{
    uint8_t Real_Val = 0;
    if(Val >= 1)
    {
        Real_Val = 1;
    }

    if(KO1 == KOx)
    {
        User_GPIO_Set(HEATER1, Real_Val);
    }
    else if(KO2 == KOx)
    {
        User_GPIO_Set(HEATER2, Real_Val);
    }
    else if(KO3 == KOx)
    {
        User_GPIO_Set(HEATER3, Real_Val);
    }
    else if(KO4 == KOx)
    {
        User_GPIO_Set(HEATER4, Real_Val);
    }
    else if(KO5 == KOx)
    {
        User_GPIO_Set(HEATER5, Real_Val);
    }
    else if(KO6 == KOx)
    {
        User_GPIO_Set(HEATER6, Real_Val);
    }
    else if(KO7 == KOx)
    {
        User_GPIO_Set(HEATER7, Real_Val);
    }
    else if(KO8 == KOx)
    {
        User_GPIO_Set(HEATER8, Real_Val);
    }
    else if(KO9 == KOx)
    {
        User_GPIO_Set(HEATER9, Real_Val);
    }
    else if(KO10 == KOx)
    {
        User_GPIO_Set(HEATER10, Real_Val);
    }
    else if(KO11 == KOx)
    {
        User_GPIO_Set(HEATER11, Real_Val);
    }
    else if(KO12 == KOx)
    {
        User_GPIO_Set(HEATER12, Real_Val);
    }
    else if(KO13 == KOx)
    {
        User_GPIO_Set(HEATER13, Real_Val);
    }
    else if(KO14 == KOx)
    {
        User_GPIO_Set(HEATER14, Real_Val);
    }
    else if(KO15 == KOx)
    {
        User_GPIO_Set(HEATER15, Real_Val);
    }
    else if(KO16 == KOx)
    {
        User_GPIO_Set(HEATER16, Real_Val);
    }
}
