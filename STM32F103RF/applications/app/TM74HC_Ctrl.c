/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-27     IP155       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include "TM74HC_Ctrl.h"
#include "drv_common.h"

#include "sys.h"

uint8_t  TM74Bits[5] = {0};

#define LED_DATA_PIN    GET_PIN(C, 0)
#define LED_CLK_PIN     GET_PIN(A, 0)
#define LED_EN_PIN      GET_PIN(C, 2)
#define LED_RLK_PIN     GET_PIN(C, 3)


#define DATE_H()        GPIOC->BSRR = GPIO_PIN_0;       //rt_pin_write(LED_DATA_PIN, PIN_HIGH)
#define DATE_L()        GPIOC->BSRR = GPIO_PIN_0 << 16; //rt_pin_write(LED_DATA_PIN, PIN_LOW)

#define CLK_H()         GPIOA->BSRR = GPIO_PIN_0;       //rt_pin_write(LED_CLK_PIN, PIN_HIGH)
#define CLK_L()         GPIOA->BSRR = GPIO_PIN_0 << 16; //rt_pin_write(LED_CLK_PIN, PIN_LOW)

#define EN_H()          GPIOC->BSRR = GPIO_PIN_2;       //rt_pin_write(LED_EN_PIN, PIN_HIGH)
#define EN_L()          GPIOC->BSRR = GPIO_PIN_2 << 16; //rt_pin_write(LED_EN_PIN, PIN_LOW)

#define RLK_H()         GPIOC->BSRR = GPIO_PIN_3;       //rt_pin_write(LED_RLK_PIN, PIN_HIGH)
#define RLK_L()         GPIOC->BSRR = GPIO_PIN_3<< 16;  //rt_pin_write(LED_RLK_PIN, PIN_LOW)

void TM74HC_GPIO_Init(void)
{
    rt_pin_mode(LED_DATA_PIN, PIN_MODE_OUTPUT);
    rt_pin_mode(LED_CLK_PIN,  PIN_MODE_OUTPUT);
    rt_pin_mode(LED_EN_PIN,   PIN_MODE_OUTPUT);
    rt_pin_mode(LED_RLK_PIN,  PIN_MODE_OUTPUT);

    RLK_L();
    EN_L();
}


void LED_Show(uint8_t date)
{
    int i = 0;

    for(i=0; i<8; i++)
    {
        if(date&0x01){
            DATE_H();
        }
        else {
            DATE_L();
        }
        CLK_H();

        CLK_L();
        date >>= 1;
    }

}









void User_Drv_GPIO_En(void)
{
    RLK_L();
//    EN_L();
    LED_Show(TM74Bits[0]);
    LED_Show(TM74Bits[1]);
    LED_Show(TM74Bits[2]);
    LED_Show(TM74Bits[3]);
    LED_Show(TM74Bits[4]);

    CLK_L();
    DATE_L();

    RLK_H();
    RLK_L();
//    EN_H();
}

// PIN控制
rt_mutex_t TM74_Mutex = RT_NULL;
rt_err_t User_GPIO_Set(uint8_t GPIO_Type, uint8_t New_Level)
{
    rt_mutex_take(TM74_Mutex, RT_WAITING_FOREVER);

    set_bit_at_address(TM74Bits, GPIO_Type, New_Level);
    User_Drv_GPIO_En();

    rt_mutex_release(TM74_Mutex);
    return RT_EOK;
}

// PIN读取
uint8_t User_GPIO_Get(uint8_t GPIO_Type)
{
    return get_bit_at_address(TM74Bits, GPIO_Type);
}

void TM74HC_Dout_Init(void)
{
    User_GPIO_Set(HEATER10         , 0);    // 加热器控制:1打开 0关闭
    User_GPIO_Set(HEATER9          , 0);    // 加热器控制:1打开 0关闭
    User_GPIO_Set(HEATER8          , 0);    // 加热器控制:1打开 0关闭
    User_GPIO_Set(HEATER7          , 0);    // 加热器控制:1打开 0关闭
    User_GPIO_Set(HEATER16         , 0);    // 加热器控制:1打开 0关闭
    User_GPIO_Set(HEATER15         , 0);    // 加热器控制:1打开 0关闭
    User_GPIO_Set(HEATER14         , 0);    // 加热器控制:1打开 0关闭
    User_GPIO_Set(HEATER13         , 0);    // 加热器控制:1打开 0关闭

    User_GPIO_Set(HEATER12         , 0);    // 加热器控制:1打开 0关闭
    User_GPIO_Set(HEATER6          , 0);    // 加热器控制:1打开 0关闭
    User_GPIO_Set(HEATER5          , 0);    // 加热器控制:1打开 0关闭
    User_GPIO_Set(HEATER4          , 0);    // 加热器控制:1打开 0关闭
    User_GPIO_Set(HEATER3          , 0);    // 加热器控制:1打开 0关闭
    User_GPIO_Set(HEATER2          , 0);    // 加热器控制:1打开 0关闭
    User_GPIO_Set(HEATER1          , 0);    // 加热器控制:1打开 0关闭
    User_GPIO_Set(HEATER11         , 0);    // 加热器控制:1打开 0关闭

    User_GPIO_Set(SYS_FAULT        , 0);    // 系统故障KO控制，1继电器闭合 0继电器打开
    User_GPIO_Set(BEEP             , 0);    // 蜂鸣器
    User_GPIO_Set(H2_MAKEPWRCTR    , 0);    // 制氧风扇电源控制:1打开 0关闭
    User_GPIO_Set(PILEFANSWITCHCTR , 0);    // 离心风扇电源控制:1打开 0关闭
    User_GPIO_Set(PUMPSWITCHCTR    , 0);    // 水泵电源控制:1打开 0关闭
    User_GPIO_Set(IGNITERCTR       , 0);    // 点火控制:1打火 0关闭
    User_GPIO_Set(RESERVED_OUT6    , 0);    // 预留控制:1打开阀门 0关闭阀门
    User_GPIO_Set(RESERVED_OUT5    , 0);    // 预留控制:1打开阀门 0关闭阀门

    User_GPIO_Set(RESERVED_OUT4    , 0);    // 预留控制:1打开阀门 0关闭阀门
    User_GPIO_Set(RESERVED_OUT3    , 0);    // 预留控制:1打开阀门 0关闭阀门
    User_GPIO_Set(RESERVED_OUT2    , 0);    // 预留控制:1打开阀门 0关闭阀门
    User_GPIO_Set(AIR_OUT_CTRL     , 0);    // 预留控制:1打开阀门 0关闭阀门,修改为进气阀前的出气控制
    User_GPIO_Set(DC_TOUCH_CTRL    , 0);    // 直流接触器控制:1打开 0关闭
    User_GPIO_Set(AS_CTRL          , 0);    // 安培秒阀控制:1打开阀门 0关闭阀门
    User_GPIO_Set(GO_CRTL          , 0);    // 出气阀控制:1打开阀门 0关闭阀门
    User_GPIO_Set(GI_CRTL          , 0);    // 进气阀控制:1打开阀门 0关闭阀门

    User_GPIO_Set(HW_CTRL          , 0);    // 热水阀控制:1打开阀门 0关闭阀门
    User_GPIO_Set(CW_CTRL          , 0);    // 冷水阀控制:1打开阀门 0关闭阀门
    User_GPIO_Set(CS4              , 1);    // 热电偶4采样芯片片选，低有效
    User_GPIO_Set(CS3              , 1);    // 热电偶3采样芯片片选，低有效
    User_GPIO_Set(CS2              , 1);    // 热电偶2采样芯片片选，低有效
    User_GPIO_Set(CS1              , 1);    // 热电偶1采样芯片片选，低有效
    User_GPIO_Set(SW_CRL2          , 0);    // 模拟开关CD4051BMT/TR通道控制
    User_GPIO_Set(SW_CRL1          , 0);    // 模拟开关CD4051BMT/TR通道控制

    User_GPIO_Set(BEEP, 1);
    rt_thread_mdelay(1000);
    User_GPIO_Set(BEEP, 0);
}


void TM74HC_Init(void)
{
    TM74_Mutex = rt_mutex_create("TM74_Mutex", RT_IPC_FLAG_PRIO);

    TM74HC_GPIO_Init();

    TM74HC_Dout_Init();
}


void TM74HC_Cmd(int argc, char **argv)
{
    if(argc >= 3)
    {
        uint8_t ch = 0;
        uint8_t val = 0;
        ch = atoi(argv[1]);
        val = atoi(argv[2]);
        User_GPIO_Set(ch, val);
//        set_bit_at_address(TM74Bits, ch, val);
//        User_Drv_GPIO_En();
    }
}
MSH_CMD_EXPORT(TM74HC_Cmd, TM74HC_Cmd);

