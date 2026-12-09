/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-10     IP155       the first version
 */
#include "Air_Pressure.h"
#include <rtdevice.h>


#define PRESSURE_RELIEF GET_PIN(B, 7)
struct Air_Pressure_Str Air_Pressure = {0};


void Pressure_Relief_GPIO_IRQ_CB(void *args)
{
    Air_Pressure.Pressure_Relief_Cnt++;
}

void Pressure_Relief_GPIO_Init(void)
{
    rt_pin_mode(PRESSURE_RELIEF, PIN_MODE_INPUT_PULLUP);
    /* 绑定中断，下降沿模式，回调函数名为zero_detect_callback */
    rt_pin_attach_irq(PRESSURE_RELIEF, PIN_IRQ_MODE_RISING, (void*)Pressure_Relief_GPIO_IRQ_CB, RT_NULL);
    /* 使能中断 */
    rt_pin_irq_enable(PRESSURE_RELIEF, PIN_IRQ_ENABLE);
}

void Air_Pressure_Init(void)
{
    Pressure_Relief_GPIO_Init();
}
