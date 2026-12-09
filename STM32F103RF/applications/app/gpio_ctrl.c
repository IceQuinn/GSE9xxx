/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-26     IP155       the first version
 */
#include "gpio_ctrl.h"
#include "TM74HC_Ctrl.h"


/* 外置温传4通道采集切换 */
void SW_Channel_Set(uint8_t new_chal)
{
    if(1 == new_chal)
    {
        User_GPIO_Set(SW_CRL1, 0);
        User_GPIO_Set(SW_CRL2, 0);
    }
    else if(2 == new_chal)
    {
        User_GPIO_Set(SW_CRL1, 1);
        User_GPIO_Set(SW_CRL2, 0);
    }
    else if(3 == new_chal)
    {
        User_GPIO_Set(SW_CRL1, 0);
        User_GPIO_Set(SW_CRL2, 1);
    }
    else if(4 == new_chal)
    {
        User_GPIO_Set(SW_CRL1, 1);
        User_GPIO_Set(SW_CRL2, 1);
    }
}

/* 冷加热电磁阀控制 */
uint8_t COLD_SV_Sta = 0;
void COLD_SV_Ctrl(uint8_t new_ctrl)
{
    if(new_ctrl == COLD_SV_Sta)
    {
        return ;
    }

    if(0 == new_ctrl)
    {
        rt_kprintf("[%d]COLD_SV_Ctrl -> 0\n", rt_tick_get()/1000);
        User_GPIO_Set(CW_CTRL, 0);
    }
    else
    {
        rt_kprintf("[%d]COLD_SV_Ctrl -> 1\n", rt_tick_get()/1000);
        User_GPIO_Set(CW_CTRL, 1);
    }
    COLD_SV_Sta = new_ctrl;
}
uint8_t Get_COLD_SV(void)
{
    return COLD_SV_Sta;
}

/* 重整器电磁阀控制 */
uint8_t REFORMER_SV_Sta = 0;
void REFORMER_SV_Ctrl(uint8_t new_ctrl)
{
    if(REFORMER_SV_Sta == new_ctrl)
    {
        return ;
    }
    if(0 == new_ctrl)
    {
        rt_kprintf("[%d]REFORMER_SV_Ctrl -> 0\n", rt_tick_get()/1000);
        User_GPIO_Set(HW_CTRL, 0);
    }
    else
    {
        rt_kprintf("[%d]REFORMER_SV_Ctrl -> 1\n", rt_tick_get()/1000);
        User_GPIO_Set(HW_CTRL, 1);
    }
    REFORMER_SV_Sta = new_ctrl;
}
uint8_t Get_REFORMER_SV(void)
{
    return REFORMER_SV_Sta;
}

/* 进气电磁阀控制 */
uint8_t AIR_INLET_Sta = 0;
void AIR_INLET_Ctrl(uint8_t new_ctrl)
{
    if(AIR_INLET_Sta == new_ctrl)
    {
        return ;
    }
    if(0 == new_ctrl)
    {
        rt_kprintf("[%d]AIR_INLET_Sta -> 0\n", rt_tick_get()/1000);
        User_GPIO_Set(GI_CRTL, 0);
    }
    else
    {
        rt_kprintf("[%d]AIR_INLET_Sta -> 1\n", rt_tick_get()/1000);
        User_GPIO_Set(GI_CRTL, 1);
    }
    AIR_INLET_Sta = new_ctrl;
}
uint8_t Get_AIR_INLET(void)
{
    return AIR_INLET_Sta;
}

/* 放气电磁阀控制，进气阀前端 */
uint8_t AIR_OUTLET_Sta = 0;
void AIR_OUTLET_Ctrl(uint8_t new_ctrl)
{
    if(AIR_OUTLET_Sta == new_ctrl)
    {
        return ;
    }
    if(0 == new_ctrl)
    {
        rt_kprintf("[%d]AIR_OUTLET_Sta -> 0\n", rt_tick_get()/1000);
        User_GPIO_Set(AIR_OUT_CTRL, 0);
    }
    else
    {
        rt_kprintf("[%d]AIR_OUTLET_Sta -> 1\n", rt_tick_get()/1000);
        User_GPIO_Set(AIR_OUT_CTRL, 1);
    }
    AIR_OUTLET_Sta = new_ctrl;
}
uint8_t Get_AIR_OUTLET(void)
{
    return AIR_OUTLET_Sta;
}

/* 泄压电磁阀控制 */
uint8_t AIR_ELEC_OUTLET_Sta = 0;
void AIR_ELEC_OUTLET_Ctrl(uint8_t new_ctrl)
{
    if(AIR_ELEC_OUTLET_Sta == new_ctrl)
    {
        return ;
    }
    if(0 == new_ctrl)
    {
        rt_kprintf("[%d]AIR_ELEC_OUTLET_Sta -> 0\n", rt_tick_get()/1000);
        User_GPIO_Set(GO_CRTL, 0);
    }
    else
    {
        rt_kprintf("[%d]AIR_ELEC_OUTLET_Sta -> 1\n", rt_tick_get()/1000);
        User_GPIO_Set(GO_CRTL, 1);
    }
    AIR_ELEC_OUTLET_Sta = new_ctrl;
}
uint8_t Get_AIR_ELEC_OUTLET(void)
{
    return AIR_ELEC_OUTLET_Sta;
}

/* 安培秒电磁阀控制 */
uint8_t AIR_ELEC_AMPERE_Sta = 0;
void AIR_ELEC_AMPERE_Ctrl(uint8_t new_ctrl)
{
    if(AIR_ELEC_AMPERE_Sta == new_ctrl)
    {
        return ;
    }
    if(0 == new_ctrl)
    {
        rt_kprintf("[%d]AIR_ELEC_AMPERE_Sta -> 0\n", rt_tick_get()/1000);
        User_GPIO_Set(AS_CTRL, 0);
    }
    else
    {
        rt_kprintf("[%d]AIR_ELEC_AMPERE_Sta -> 1\n", rt_tick_get()/1000);
        User_GPIO_Set(AS_CTRL, 1);
    }
    AIR_ELEC_AMPERE_Sta = new_ctrl;
}
uint8_t Get_AIR_ELEC_AMPERE(void)
{
    return AIR_ELEC_AMPERE_Sta;
}

uint8_t  Ampere_Ctrl_Mode = AMPERE_OFF; // 运行模式
void Ampere_Ctrl(uint8_t new_mode)
{
    if(AMPERE_6S_CTRL == new_mode)
    {
        rt_kprintf("[%d]Ampere Ctrl: AMPERE_6S_CTRL\n", rt_tick_get()/1000);
        Ampere_Ctrl_Mode = new_mode;
    }
    else if(AMPERE_12S_CTRL == new_mode)
    {
        rt_kprintf("[%d]Ampere Ctrl: AMPERE_12S_CTRL\n", rt_tick_get()/1000);
        Ampere_Ctrl_Mode = new_mode;
    }
}
uint8_t Get_AIR_ELEC_AMPERE_Mode(void)
{
    return Ampere_Ctrl_Mode;
}

/* 直流接触器控制 */
uint8_t DC_OUT_Sta = 0;
void DC_OUT_Ctrl(uint8_t new_ctrl)
{
    if(DC_OUT_Sta == new_ctrl)
    {
        return ;
    }
    if(0 == new_ctrl)
    {
        rt_kprintf("[%d]DC_OUT_Sta -> 0\n", rt_tick_get()/1000);
        User_GPIO_Set(DC_TOUCH_CTRL, 0);
    }
    else
    {
        rt_kprintf("[%d]DC_OUT_Sta -> 1\n", rt_tick_get()/1000);
        User_GPIO_Set(DC_TOUCH_CTRL, 1);
    }
    DC_OUT_Sta = new_ctrl;
}
uint8_t Get_DC_OUT(void)
{
    return DC_OUT_Sta;
}

void BEEP_Ctrl(uint16_t delay)
{
    User_GPIO_Set(BEEP, 1);
    rt_thread_mdelay(delay);
    User_GPIO_Set(BEEP, 0);
}



uint8_t Fire_Status = FIRE_OFF;
void FIRE_GPIO_Ctrl(uint8_t new_set)
{

    if(Fire_Status == new_set)
    {
        return ;
    }
    Fire_Status = new_set;
    //TODO 控制点火器GPIO
    if(FIRE_OFF == Fire_Status)
    {
        rt_kprintf("[%d]Fire GPIO -> 0\n", rt_tick_get()/1000);
//        User_GPIO_Set(IGNITERCTR, 0);
        User_GPIO_Set(HEATER1, 0);  // 由于硬件24V功率不够，点火会拉跨电源，暂时修改为继电器控制点火器
    }
    else
    {
        rt_kprintf("[%d]Fire GPIO -> 1\n", rt_tick_get()/1000);
//        User_GPIO_Set(IGNITERCTR, 1);
        User_GPIO_Set(HEATER1, 1);  // 由于硬件24V功率不够，点火会拉跨电源，暂时修改为继电器控制点火器
    }
}
uint8_t Get_FIRE(void)
{
    return Fire_Status;
}

/* 点火器模式控制 */
uint8_t Fire_Ctrl_Mode = FIRE_IDLE; // 运行模式
uint8_t Fire_Ctrl_Cnt = 0;          // 运行几次。0表示不限制
void FIRE_Ctrl(uint8_t new_mode, uint8_t Cnt)
{
    Fire_Ctrl_Mode = new_mode;
    if(FIRE_IDLE == new_mode)
        rt_kprintf("[%d]Fire Ctrl: FIRE_IDLE\n", rt_tick_get()/1000);
    else if (FIRE_EN_5S_DIS_15S == new_mode)
        rt_kprintf("[%d]Fire Ctrl: FIRE_EN_30S_DIS_5MIN\n", rt_tick_get()/1000);
    else if (FIRE_EN_5S_DIS_25S == new_mode)
        rt_kprintf("[%d]Fire Ctrl: FIRE_EN_1MIN_DIS_5MIN\n", rt_tick_get()/1000);
    else if (FIRE_OPEN == new_mode)
        rt_kprintf("[%d]Fire Ctrl: FIRE_OPEN\n", rt_tick_get()/1000);
    else if (FIRE_CLOSE == new_mode)
        rt_kprintf("[%d]Fire Ctrl: FIRE_CLOSE\n", rt_tick_get()/1000);
    Fire_Ctrl_Cnt = Cnt;
}

uint8_t Get_FIRE_Mode(void)
{
    return Fire_Ctrl_Mode;
}

uint32_t Fire_Ctrl_Tick = 0;
void Fire_Ctrl_Loop(void)
{
    switch (Fire_Ctrl_Mode)
    {
        case FIRE_IDLE: //空闲
            Fire_Ctrl_Tick = rt_tick_get();
            break;
        case FIRE_EN_5S_DIS_15S:  // 工作5s,停止15s,FIRE_EN_5S_DIS_15S
        {
            if((rt_tick_get() - Fire_Ctrl_Tick) < 5*1000)
            {
                FIRE_GPIO_Ctrl(FIRE_ON);
            }
            else if ((rt_tick_get() - Fire_Ctrl_Tick) < (15*1000+5*1000))
            {
                FIRE_GPIO_Ctrl(FIRE_OFF);
            }
            else
            {
                if(0 != Fire_Ctrl_Cnt)
                {
                    Fire_Ctrl_Cnt--;
                    if(0 == Fire_Ctrl_Cnt)
                    {
                        FIRE_Ctrl(FIRE_CLOSE, 0);
                    }
                }
                Fire_Ctrl_Tick = rt_tick_get();
            }
        }
            break;
        case FIRE_EN_5S_DIS_25S: // 工作5s，停止25s,FIRE_EN_5S_DIS_25S
        {
            if((rt_tick_get() - Fire_Ctrl_Tick) < 5*1000)
            {
                FIRE_GPIO_Ctrl(FIRE_ON);
            }
            else if ((rt_tick_get() - Fire_Ctrl_Tick) < (25*1000+5*1000))
            {
                FIRE_GPIO_Ctrl(FIRE_OFF);
            }
            else
            {
                Fire_Ctrl_Tick = rt_tick_get();
            }
        }
            break;
        case FIRE_OPEN:     // 手动开
            FIRE_GPIO_Ctrl(FIRE_ON);
            Fire_Ctrl_Tick = rt_tick_get();
            break;
        case FIRE_CLOSE:    // 手动开
            FIRE_GPIO_Ctrl(FIRE_OFF);
            Fire_Ctrl_Tick = rt_tick_get();
            break;
        default:
            Fire_Ctrl_Tick = rt_tick_get();
            break;
    }
}


uint32_t Ampere_Ctrl_Tick = 0;
void Ampere_Ctrl_Loop(void)
{
    switch (Ampere_Ctrl_Mode)
    {
        case AMPERE_OFF:
            Ampere_Ctrl_Tick = rt_tick_get();
            break;
        case AMPERE_6S_CTRL:
            if((rt_tick_get() - Ampere_Ctrl_Tick) > 6*1000)
            {
                AIR_ELEC_AMPERE_Ctrl(1);
                AIR_ELEC_AMPERE_Ctrl(0);
                Ampere_Ctrl_Tick = rt_tick_get();
            }
            break;
        case AMPERE_12S_CTRL:
            if((rt_tick_get() - Ampere_Ctrl_Tick) > 12*1000)
            {
                AIR_ELEC_AMPERE_Ctrl(1);
                AIR_ELEC_AMPERE_Ctrl(0);
                Ampere_Ctrl_Tick = rt_tick_get();
            }
            break;
        default:
            Ampere_Ctrl_Tick = rt_tick_get();
            break;
    }
}

void gpio_ctrl_thread_entry(void* p)
{
    while(1)
    {
        Fire_Ctrl_Loop();
        Ampere_Ctrl_Loop();
        rt_thread_mdelay(500);
    }
}
