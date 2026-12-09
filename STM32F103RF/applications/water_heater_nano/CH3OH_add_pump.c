/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-09-27     IP155       the first version
 */
#include "CH3OH_add_pump.h"
#include "TM74HC_Ctrl.h"


// 补充甲醇泵开关控制
uint8_t CH3OH_Add_Pump_Sta = 0; // 0：空闲，1：启动
void CH3OH_Add_Pump_Set(uint8_t New_Sta)
{
    if(CH3OH_Add_Pump_Sta != New_Sta)
    {
        if(New_Sta)
        {
            rt_kprintf("[%d]CH3OH_Add_Pump_Set -> 1\n", rt_tick_get()/1000);
            User_GPIO_Set(HEATER3, 1);
        }
        else
        {
            rt_kprintf("[%d]CH3OH_Add_Pump_Set -> 0\n", rt_tick_get()/1000);
            User_GPIO_Set(HEATER3, 0);
        }
        CH3OH_Add_Pump_Sta = New_Sta;
    }
}

