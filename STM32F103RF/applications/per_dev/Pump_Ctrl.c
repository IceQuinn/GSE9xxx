/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-08     IP155       the first version
 */
/* 水泵控制
 *
 * 水泵电源控制，串转并输出引脚控制
 * 水泵控速，   通过类SPI接口(DAC_Din/DAC_Clk/DAC_Sync)和DAC8551IDGKR模块通信，输出DAC信号
 * 水泵溃速， PC4，脉冲信号
 *  */

#include "Pump_Ctrl.h"
#include <rtdevice.h>
#include "TM74HC_Ctrl.h"


struct PUMP_Para_Str
{
    uint8_t Pwr_Sta;    // 电源状态
    uint16_t Ctrl_Speed; // 控制速度
    uint8_t FeedBack_Speed; // 反馈速度
};

struct PUMP_Para_Str PUMP_Para = {0};


// ----------------------------------------------------------------------------------------------------电源控制
/* 水泵电源初始化 */
void PUMP_PWR_Init(void)
{
    User_GPIO_Set(PUMPSWITCHCTR, 0);
    PUMP_Para.Pwr_Sta = 0;
}

void PUMP_PWR_Ctrl(uint8_t Ctrl)
{
    if(0 == Ctrl)
    {
        rt_kprintf("[%d]PUMP PWR -> 0\n", rt_tick_get()/1000);
        User_GPIO_Set(PUMPSWITCHCTR, 0);
        PUMP_Para.Pwr_Sta = 0;
    }
    else
    {
        rt_kprintf("[%d]PUMP PWR -> 1\n", rt_tick_get()/1000);
        User_GPIO_Set(PUMPSWITCHCTR, 1);
        PUMP_Para.Pwr_Sta = 1;
    }
}
/* 获取水泵电源状态 */
uint8_t Get_Pump_Pwr(void)
{
    return PUMP_Para.Pwr_Sta;
}


void PUMP_PWR_Cmd(int argc, char **argv)
{
    uint8_t Cmd = 0;
    if(argc >= 2)
    {
        Cmd = atoi(argv[1]);
        PUMP_PWR_Ctrl(Cmd);
    }
}
MSH_CMD_EXPORT(PUMP_PWR_Cmd, PUMP_PWR_Cmd);

// ----------------------------------------------------------------------------------------------------速度控制
#define DAC_SYNC    GET_PIN(A, 15)
#define DAC_CLK     GET_PIN(B, 3)
#define DAC_DIN     GET_PIN(B, 5)

#define DAC_SYNC_H()    rt_pin_write(DAC_SYNC, PIN_HIGH)
#define DAC_SYNC_L()    rt_pin_write(DAC_SYNC, PIN_LOW)

#define DAC_CLK_H()     rt_pin_write(DAC_CLK, PIN_HIGH)
#define DAC_CLK_L()     rt_pin_write(DAC_CLK, PIN_LOW)

#define DAC_DIN_H()     rt_pin_write(DAC_DIN, PIN_HIGH)
#define DAC_DIN_L()     rt_pin_write(DAC_DIN, PIN_LOW)

/* 水泵控速 */
void PUMP_Ctrl_Init(void)
{
    rt_pin_mode(DAC_SYNC, PIN_MODE_OUTPUT);
    rt_pin_mode(DAC_CLK,  PIN_MODE_OUTPUT);
    rt_pin_mode(DAC_DIN,  PIN_MODE_OUTPUT);

    DAC_SYNC_H();
    DAC_CLK_L();
}

void PUM_Ctrl_Send(uint32_t Din)
{
    DAC_SYNC_L();
    for (int i = 23; i >= 0; --i)
    {
        DAC_CLK_H();
        if((Din >> i) & 1)
        {
            DAC_DIN_H();
        }
        else
        {
            DAC_DIN_L();
        }
        DAC_CLK_L();
    }
    DAC_SYNC_H();
    DAC_CLK_L();
}

/*
 * VO = Din/65535 * Vref
 *  */
#define PUMP_RATE       1000
uint32_t g_Din = 0;
void PUMP_Speed_Ctrl(uint16_t rate)
{
    RT_ASSERT((0 <= rate) && (rate <= PUMP_RATE));
    PUMP_PWR_Ctrl(rate);
    rt_kprintf("[%d]PUMP CTRL -> %d\n", rt_tick_get()/1000, rate);
    PUMP_Para.Ctrl_Speed = rate;
    g_Din = (1.0*PUMP_Para.Ctrl_Speed/PUMP_RATE) * 65535.0;
    PUM_Ctrl_Send(g_Din);
}

void Show_Pump(void)
{
    uint32_t Vout = 0;
    rt_kprintf("Pump rate       = %d\n", PUMP_Para.Ctrl_Speed);
    rt_kprintf("Pump Din(24bit) = %d\n" , g_Din);
    Vout = PUMP_Para.Ctrl_Speed*3.3;  // ×1000
    rt_kprintf("Pump Vo         = %d.%d\n" , Vout/PUMP_RATE, Vout%PUMP_RATE);
}
MSH_CMD_EXPORT(Show_Pump, Show_Pump);

void PUMP_Ctrl_Cmd(int argc, char **argv)
{
    uint8_t rate = 0;
    if(argc >= 2)
    {
        rate = atoi(argv[1]);
        PUMP_Speed_Ctrl(rate);
        Show_Pump();
    }
}
MSH_CMD_EXPORT(PUMP_Ctrl_Cmd, PUMP_Ctrl_Cmd);

// 获取控制数值
uint16_t Get_Pump_Ctrl_Val(void)
{
    return PUMP_Para.Ctrl_Speed;
}

// ----------------------------------------------------------------------------------------------------反馈判断
#define PUMP_SPEED  GET_PIN(C, 4)

uint32_t Pump_Last_Tick = 0;
uint8_t  Pump_Tick_Flg = 0;


static rt_timer_t Pump_Speed_Timer;      //泵反馈定时器
uint32_t Pump_Speed_Time_Out = 1000;  //未收到泵反馈超时时间

void Pump_Speed_CB(void  *args)
{
    PUMP_Para.FeedBack_Speed = 0;
    Pump_Tick_Flg = 0;
    rt_kprintf("Pump Stoped\n");
}

void Pump_Speed_Irq_CB(void  *args)
{
#if 0
    uint32_t Pump_This_Tick = 0;
    uint32_t Tick_Diff = 0;
    if(0 == Pump_Tick_Flg)
    {
        Pump_Last_Tick = rt_tick_get();
        Pump_Tick_Flg = 1;;
    }
    else
    {
        Pump_This_Tick = rt_tick_get();
        Tick_Diff = Pump_This_Tick - Pump_Last_Tick;
        PUMP_Para.FeedBack_Speed = 1000/Tick_Diff;
        Pump_Last_Tick = Pump_This_Tick;
    }

    rt_timer_stop(Pump_Speed_Timer);
    rt_timer_control(Pump_Speed_Timer, RT_TIMER_CTRL_SET_TIME, &Pump_Speed_Time_Out);
    rt_timer_start(Pump_Speed_Timer);
#endif
}
MSH_CMD_EXPORT(Pump_Speed_Irq_CB, Pump_Speed_Irq_CB);

void Pump_Speed_Init(void)
{
    rt_pin_mode(PUMP_SPEED, PIN_MODE_INPUT);
    /* 绑定中断，下降沿模式，回调函数名为zero_detect_callback */
//    rt_pin_attach_irq(PUMP_SPEED, PIN_IRQ_MODE_FALLING, (void*)Pump_Speed_Irq_CB, RT_NULL);
    /* 使能中断 */
    rt_pin_irq_enable(PUMP_SPEED, PIN_IRQ_ENABLE);

    Pump_Speed_Timer = rt_timer_create("air_elec_ampere",//软定时器名称
                             Pump_Speed_CB,             //超时回调函数
                             RT_NULL,                   //参数为0
                             Pump_Speed_Time_Out,       //超时时间
                             RT_TIMER_FLAG_ONE_SHOT);   //周期性
}

/* 获取水泵反馈速度 */
uint8_t Get_Pump_Feedback(void)
{
    return PUMP_Para.FeedBack_Speed;
}


void Pump_Init(void)
{
    // 电源控制
    PUMP_PWR_Init();
    // 输出控制初始化
    PUMP_Ctrl_Init();
//    PUM_Ctrl_Send(0);
    // 馈速
    Pump_Speed_Init();
}
