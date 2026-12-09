/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-16     IP155       the first version
 */
#include "Pile_Fan_Ctrl.h"
#include "TM74HC_Ctrl.h"
#include <rtdevice.h>


struct PILE_Para_Str
{
    uint8_t Pwr_Sta;    // 电源状态
    uint8_t Ctrl_Speed; // 控制速度
    uint8_t FeedBack_Speed; // 反馈速度
};

struct PILE_Para_Str PILE_Para = {0};

//------------------------------------------------------------------------------------------- 离心风机电源控制
void PILE_PWR_Init(void)
{
    User_GPIO_Set(PILEFANSWITCHCTR, 0);
    PILE_Para.Pwr_Sta = 0;
}

void PILE_PWR_Ctrl(uint8_t Ctrl)
{
    if(0 == Ctrl)
    {
        rt_kprintf("[%d]PILE_PWR -> 0\n", rt_tick_get()/1000);
        User_GPIO_Set(PILEFANSWITCHCTR, 0);
        PILE_Para.Pwr_Sta = 0;
    }
    else
    {
        rt_kprintf("[%d]PILE_PWR -> 1\n", rt_tick_get()/1000);
        User_GPIO_Set(PILEFANSWITCHCTR, 1);
        PILE_Para.Pwr_Sta = 1;
    }
}
uint8_t Get_PILE_PWR(void)
{
    return PILE_Para.Pwr_Sta;
}



//------------------------------------------------------------------------------------------- 离心风机速度控制
#define PILE_PWM_DEV_NAME        "pwm4"  /* PWM设备名称 */
#define PILE_PWM_DEV_CHANNEL     1       /* PWM通道 */

struct rt_device_pwm *pile_pwm_dev;      /* PWM设备句柄 */


rt_err_t PILE_PWM_Init(void)
{
    rt_uint32_t period, pulse;

    period = 10000000;      /* 周期为10ms，单位为纳秒ns */
    pulse = 0;              /* PWM脉冲宽度值，单位为纳秒ns */

    /* 查找设备 */
    pile_pwm_dev = (struct rt_device_pwm *)rt_device_find(PILE_PWM_DEV_NAME);
    if (pile_pwm_dev == RT_NULL)
    {
        rt_kprintf("pwm sample run failed! can't find %s device!\n", PILE_PWM_DEV_NAME);
        return RT_ERROR;
    }

    /* 设置PWM周期和脉冲宽度默认值 */
    rt_pwm_set(pile_pwm_dev, PILE_PWM_DEV_CHANNEL, period, pulse);
    /* 使能设备 */
    rt_pwm_enable(pile_pwm_dev, PILE_PWM_DEV_CHANNEL);
    return RT_EOK;
}

/* 离心风机控制 */
void PILE_Fan_Ctrl(uint8_t rate)
{
    rt_uint32_t period, pulse;

    if((rate < 0) && (100 < rate))
    {
        rt_kprintf("Error Speed = %d\n", rate);
        return ;
    }
    PILE_Para.FeedBack_Speed = rate;
    PILE_Para.FeedBack_Speed = rate;
    period = 10000000;          /* 周期为10ms，单位为纳秒ns */
    pulse = 100000*PILE_Para.FeedBack_Speed;   /* PWM脉冲宽度值，单位为纳秒ns */
    if(0 == PILE_Para.FeedBack_Speed)
    {
        PILE_PWR_Ctrl(0);
    }
    else
    {
        rt_kprintf("[%d]PILE_Fan_Ctrl: 1, Speed = %d\n", rt_tick_get()/1000, rate);
        PILE_PWR_Ctrl(1);
        rt_pwm_set(pile_pwm_dev, PILE_PWM_DEV_CHANNEL, period, pulse);
    }
}

void Show_PILE(void)
{
    rt_kprintf("PILE_Fan      = %d\n", PILE_Para.FeedBack_Speed);
}
MSH_CMD_EXPORT(Show_PILE, Show_PILE);

void PILE_Ctrl_Cmd(int argc, char **argv)
{
    uint8_t rate = 0;
    if(argc >= 2)
    {
        rate = atoi(argv[1]);
        PILE_Fan_Ctrl(rate);
        Show_PILE();
    }
}
MSH_CMD_EXPORT(PILE_Ctrl_Cmd, PILE_Ctrl_Cmd);

uint8_t Get_Pile_Fan_Speed(void)
{
    return PILE_Para.FeedBack_Speed;
}

void PILE_Init(void)
{
    PILE_PWR_Init();

    PILE_PWM_Init();
}
