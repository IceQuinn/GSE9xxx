/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-08     IP155       the first version
 */
#include "Oxygen_Fan_Ctrl.h"
#include <rtdevice.h>

#include "TM74HC_Ctrl.h"
#include "user_dac.h"

struct OXYGEN_Para_Str
{
    uint8_t Pwr_Sta;    // 电源状态
    uint8_t Ctrl_Speed; // 控制速度
    uint8_t FeedBack_Speed; // 反馈速度
};

struct OXYGEN_Para_Str OXYGEN_Para = {0};


// ----------------------------------------------------------------------------------------------------电源控制
/* 水泵电源初始化 */
void OXYGEN_PWR_Init(void)
{
    User_GPIO_Set(H2_MAKEPWRCTR, 0);
    OXYGEN_Para.Pwr_Sta = 0;
}

void OXYGEN_PWR_Ctrl(uint8_t Ctrl)
{
    if(0 == Ctrl)
    {
        rt_kprintf("[%d]OXYGEN PWR -> 0\n", rt_tick_get()/1000);
        User_GPIO_Set(H2_MAKEPWRCTR, 0);
        OXYGEN_Para.Pwr_Sta = 0;
    }
    else
    {
        rt_kprintf("[%d]OXYGEN PWR -> 1\n", rt_tick_get()/1000);
        User_GPIO_Set(H2_MAKEPWRCTR, 1);
        OXYGEN_Para.Pwr_Sta = 1;
    }
}
uint8_t Get_OXYGEN_PWR(void)
{
    return OXYGEN_Para.Pwr_Sta;
}


void OXYGEN_PWR_Cmd(int argc, char **argv)
{
    uint8_t Cmd = 0;
    if(argc >= 2)
    {
        Cmd = atoi(argv[1]);
        OXYGEN_PWR_Ctrl(Cmd);
    }
}
MSH_CMD_EXPORT(OXYGEN_PWR_Cmd, OXYGEN_PWR_Cmd);

// ---------------------------------------------------------------------------------------------------- 制氧风机速度控制
/* 制氧风扇控制 */
void Oxygen_Fan_Ctrl(uint8_t rate)
{
    OXYGEN_Para.Ctrl_Speed = rate;
    OXYGEN_PWR_Ctrl(rate);
    rt_kprintf("[%d]OXYGEN Speed -> %d\n", rt_tick_get()/1000, rate);
    DAC_SetValue(rate * 4095 / 100);
}

void Show_Oxygen(void)
{
    uint32_t Vout = 0;
    rt_kprintf("Oxygen_Fan      = %d\n", OXYGEN_Para.Ctrl_Speed);
    Vout = OXYGEN_Para.Ctrl_Speed*12;  // ×100
    rt_kprintf("Oxygen_Fan      = %d.%d\n" , Vout/100, Vout%100);
}
MSH_CMD_EXPORT(Show_Oxygen, Show_Oxygen);

void Oxygen_Ctrl_Cmd(int argc, char **argv)
{
    uint8_t rate = 0;
    if(argc >= 2)
    {
        rate = atoi(argv[1]);
        Oxygen_Fan_Ctrl(rate);
        Show_Oxygen();
    }
}
MSH_CMD_EXPORT(Oxygen_Ctrl_Cmd, Oxygen_Ctrl_Cmd);

uint8_t Get_Oxygen_Fan_Speed(void)
{
    return OXYGEN_Para.Ctrl_Speed;
}

void OXYGEN_Init(void)
{
    MX_DAC_Init();      // 制氧风扇速率控制(DAC控制方式)

    OXYGEN_PWR_Init();
}
