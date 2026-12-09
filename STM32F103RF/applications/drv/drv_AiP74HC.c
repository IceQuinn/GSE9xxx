/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-08     IP155       the first version
 */
#include "drv_AiP74HC.h"

#include <drv_common.h>
#include <rtdevice.h>

struct AiP74H_Bit AiP74H_Bits = {0};

//-------------------------------------------------------------------------------------------- 串转并驱动
#define AIP74HC_CLK     GET_PIN(B, 1)   // 时钟,下降沿采集
#define AIP74HC_EN      GET_PIN(B, 0)   // 锁存输入,低有效
#define AIP74HC_DI      GET_PIN(B, 11)  // 8bit并行输入

#define AIP74HC_CLK_H()     rt_pin_write(AIP74HC_CLK, PIN_HIGH)
#define AIP74HC_CLK_L()     rt_pin_write(AIP74HC_CLK, PIN_LOW)

#define AIP74HC_EN_H()      rt_pin_write(AIP74HC_EN, PIN_HIGH)
#define AIP74HC_EN_L()      rt_pin_write(AIP74HC_EN, PIN_LOW)

#define AIP74HC_DO_GET()      rt_pin_read(AIP74HC_DI)


void AiP74HC_GPIO_Init(void)
{
    rt_pin_mode(AIP74HC_CLK, PIN_MODE_OUTPUT);
    rt_pin_mode(AIP74HC_EN,  PIN_MODE_OUTPUT);
    rt_pin_mode(AIP74HC_DI,  PIN_MODE_INPUT);

    AIP74HC_EN_H();
    AIP74HC_CLK_L();
}

uint8_t Get_AiP74HC_Data(void)
{
    uint8_t Data = 0;
    uint8_t Read_Bit = 0;
    AIP74HC_EN_L();
    AIP74HC_EN_H();

    for (int i = 7; i >= 0; --i)
    {
        Read_Bit = AIP74HC_DO_GET();
        Data |= Read_Bit << i;
        AIP74HC_CLK_H();
        AIP74HC_CLK_L();
    }
    return Data;
}

//-------------------------------------------------------------------------------------------- 按键判断
uint32_t g_Btn_Start_Tick = 0;
extern void Start_Engine(void);
void Btn_Start_Chaeck(uint8_t level)
{
    if(0 == level)
    {
        g_Btn_Start_Tick = rt_tick_get();
    }
    else
    {
        if((rt_tick_get() - g_Btn_Start_Tick) > 100)
        {
            // 按键有效
            Start_Engine();
            g_Btn_Start_Tick = rt_tick_get();
        }
    }
}

uint32_t g_Btn_Stop_Tick = 0;
extern void Stop_Engine(void);
void Btn_Stop_Chaeck(uint8_t level)
{
    if(0 == level)
    {
        g_Btn_Stop_Tick = rt_tick_get();
    }
    else
    {
        if((rt_tick_get() - g_Btn_Stop_Tick) > 100)
        {
            // 按键有效
            Stop_Engine();
            g_Btn_Stop_Tick = rt_tick_get();
        }
    }
}

// 外置水箱水位获取
uint8_t Ex_Tank_Level_Get(uint8_t No)
{
    if(EX_TANK_NO1 == No)
    {
        if((0 == AiP74H_Bits.KI_Q_01) && (0 == AiP74H_Bits.KI_Q_02))
        {
            return EX_TANK_HIGH;
        }
//        else if ((0 == AiP74H_Bits.KI_Q_01) && (1 == AiP74H_Bits.KI_Q_02))
//        {
//            return EX_TANK_MED;
//        }
        else if ((1 == AiP74H_Bits.KI_Q_01) && (0 == AiP74H_Bits.KI_Q_02))
        {
            return EX_TANK_LOW;
        }
    }
    else if (EX_TANK_NO2 == No)
    {
        if((0 == AiP74H_Bits.KI_Q_03) && (0 == AiP74H_Bits.KI_Q_04))
        {
            return EX_TANK_HIGH;
        }
//        else if ((0 == AiP74H_Bits.KI_Q_03) && (1 == AiP74H_Bits.KI_Q_04))
//        {
//            return EX_TANK_MED;
//        }
        else if ((1 == AiP74H_Bits.KI_Q_03) && (0 == AiP74H_Bits.KI_Q_04))
        {
            return EX_TANK_LOW;
        }
    }
}





void AiP74HC_Thread_Entry(void *p)
{
    AiP74HC_GPIO_Init();

    struct AiP74H_Bit AiP74H_Bits_Temp = {0};
    while(1)
    {
        AiP74H_Bits_Temp.Data_Bit = Get_AiP74HC_Data();
//        Btn_Start_Chaeck(AiP74H_Bits_Temp.KI_01);
//        Btn_Stop_Chaeck(AiP74H_Bits_Temp.KI_02);

        AiP74H_Bits.Data_Bit = AiP74H_Bits_Temp.Data_Bit;


        rt_thread_mdelay(10);
    }
}

void Show_KI(void)
{
    rt_kprintf("ReservedINCtr1  = %d\n", AiP74H_Bits.ReservedINCtr1);
    rt_kprintf("KI_02           = %d\n", AiP74H_Bits.KI_02);
    rt_kprintf("KI_01           = %d\n", AiP74H_Bits.KI_01);
    rt_kprintf("ReservedINCtr2  = %d\n", AiP74H_Bits.ReservedINCtr2);
    rt_kprintf("KI_Q_01         = %d\n", AiP74H_Bits.KI_Q_01);
    rt_kprintf("KI_Q_02         = %d\n", AiP74H_Bits.KI_Q_02);
    rt_kprintf("KI_Q_03         = %d\n", AiP74H_Bits.KI_Q_03);
    rt_kprintf("KI_Q_04         = %d\n", AiP74H_Bits.KI_Q_04);
}
MSH_CMD_EXPORT(Show_KI, Show_KI);

// --------------------------------------------------------------------------------------- 应用接口
// 获取启动按钮状态
uint8_t Start_Btn_Get(void)
{
    return AiP74H_Bits.KI_01;
}
// 获取停止按钮状态
uint8_t Stop_Btn_Get(void)
{
    return AiP74H_Bits.KI_02;
}







