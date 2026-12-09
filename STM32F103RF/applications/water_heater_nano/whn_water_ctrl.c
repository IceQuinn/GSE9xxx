/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-09-05     IP155       the first version
 */

#include "drv_common.h"

#include "whn_water_ctrl.h"
#include "TM74HC_Ctrl.h"


// 燃气热水器水泵控制
uint8_t WHN_Water_Sta = 0;
void WHN_Water_Ctrl(uint8_t new_ctrl)
{
    if(new_ctrl == WHN_Water_Sta)
    {
        return ;
    }
    if(0 == new_ctrl)
    {
        rt_kprintf("[%d]WHN_Water_Ctrl -> 0\n", rt_tick_get()/1000);
        User_GPIO_Set(HEATER2, 0);
    }
    else
    {
        rt_kprintf("[%d]WHN_Water_Ctrl -> 1\n", rt_tick_get()/1000);
        User_GPIO_Set(HEATER2, 1);
    }
    WHN_Water_Sta = new_ctrl;
}

/* 获取燃气热水器水泵电源状态 */
uint8_t Get_WHN_Pwr(void)
{
    return WHN_Water_Sta;
}
