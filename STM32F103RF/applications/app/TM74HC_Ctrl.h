/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-27     IP155       the first version
 */
#ifndef APPLICATIONS_SRC_USER_LED_H_
#define DRIVERS_USER_DRV_USER_LED_H_

#include <drv_common.h>

enum
{
    HEATER10        ,       // 加热器控制:1打开 0关闭
    HEATER9         ,       // 加热器控制:1打开 0关闭
    HEATER8         ,       // 加热器控制:1打开 0关闭
    HEATER7         ,       // 加热器控制:1打开 0关闭
    HEATER16        ,       // 加热器控制:1打开 0关闭
    HEATER15        ,       // 加热器控制:1打开 0关闭
    HEATER14        ,       // 加热器控制:1打开 0关闭
    HEATER13        ,       // 加热器控制:1打开 0关闭

    HEATER12        ,       // 加热器控制:1打开 0关闭
    HEATER6         ,       // 加热器控制:1打开 0关闭
    HEATER5         ,       // 加热器控制:1打开 0关闭
    HEATER4         ,       // 加热器控制:1打开 0关闭
    HEATER3         ,       // 加热器控制:1打开 0关闭
    HEATER2         ,       // 加热器控制:1打开 0关闭
    HEATER1         ,       // 加热器控制:1打开 0关闭
    HEATER11        ,       // 加热器控制:1打开 0关闭

    SYS_FAULT       ,       // 系统故障KO控制，1继电器闭合 0继电器打开
    BEEP            ,       // 蜂鸣器
    H2_MAKEPWRCTR   ,       // 制氧风扇电源控制:1打开 0关闭
    PILEFANSWITCHCTR,       // 离心风扇电源控制:1打开 0关闭
    PUMPSWITCHCTR   ,       // 水泵电源控制:1打开 0关闭
    IGNITERCTR      ,       // 点火控制:1打火 0关闭
    RESERVED_OUT6   ,       // 预留控制:1打开阀门 0关闭阀门
    RESERVED_OUT5   ,       // 预留控制:1打开阀门 0关闭阀门

    RESERVED_OUT4   ,       // 预留控制:1打开阀门 0关闭阀门
    RESERVED_OUT3   ,       // 预留控制:1打开阀门 0关闭阀门
    RESERVED_OUT2   ,       // 预留控制:1打开阀门 0关闭阀门
    AIR_OUT_CTRL    ,       // 预留控制:1打开阀门 0关闭阀门,修改为进气阀前的出气控制
    DC_TOUCH_CTRL   ,       // 直流接触器控制:1打开 0关闭
    AS_CTRL         ,       // 安培秒阀控制:1打开阀门 0关闭阀门
    GO_CRTL         ,       // 泄压阀控制:1打开阀门 0关闭阀门
    GI_CRTL         ,       // 进气阀控制:1打开阀门 0关闭阀门

    HW_CTRL         ,       // 热水阀控制:1打开阀门 0关闭阀门
    CW_CTRL         ,       // 冷水阀控制:1打开阀门 0关闭阀门
    CS4             ,       // 热电偶4采样芯片片选，低有效
    CS3             ,       // 热电偶3采样芯片片选，低有效
    CS2             ,       // 热电偶2采样芯片片选，低有效
    CS1             ,       // 热电偶1采样芯片片选，低有效
    SW_CRL2         ,       // 模拟开关CD4051BMT/TR通道控制
    SW_CRL1         ,       // 模拟开关CD4051BMT/TR通道控制

    TM74BIT_MAX     ,
};

void TM74HC_Init(void);

rt_err_t User_GPIO_Set(uint8_t GPIO_Type, uint8_t New_Level);
uint8_t User_GPIO_Get(uint8_t GPIO_Type);

#endif /* APPLICATIONS_SRC_USER_LED_H_ */
