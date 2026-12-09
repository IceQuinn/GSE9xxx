/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-26     IP155       the first version
 */
#ifndef APPLICATIONS_APP_GPIO_CTRL_H_
#define APPLICATIONS_APP_GPIO_CTRL_H_

#include <drv_common.h>


/* 点火器状态 */
enum FIRE_STATUS
{
    FIRE_OFF,
    FIRE_ON,
};
/* 点火器工作模式 */
enum FIRE_CTRL_MODE
{
    FIRE_IDLE,              // 空闲
    FIRE_EN_5S_DIS_15S,     //工作5s,停止15s,FIRE_EN_5S_DIS_15S
    FIRE_EN_5S_DIS_25S,     //工作5s，停止25s,FIRE_EN_5S_DIS_25S
    FIRE_OPEN,              // 手动开
    FIRE_CLOSE,             // 手动关
};

//----------------------------------------------------------------------------------------------------
// 安培秒工作模式
enum AMPERE_CTRL_MODE
{
    AMPERE_OFF,
    AMPERE_6S_CTRL,
    AMPERE_12S_CTRL,
};
//----------------------------------------------------------------------------------------------------

/* 外置温传4通道采集切换 */
void SW_Channel_Set(uint8_t new_chal);

void    COLD_SV_Ctrl(uint8_t new_ctrl);         // 冷加热电磁阀控制
uint8_t Get_COLD_SV(void);                      // 冷加热电磁阀状态获取

void    REFORMER_SV_Ctrl(uint8_t new_ctrl);     // 重整器电磁阀控制
uint8_t Get_REFORMER_SV(void);                  // 重整器电磁阀状态获取

void    AIR_OUTLET_Ctrl(uint8_t new_ctrl);      // 出气电磁阀控制
uint8_t Get_AIR_OUTLET(void);                   // 出气电磁阀状态获取

void    AIR_INLET_Ctrl(uint8_t new_ctrl);       // 进气电磁阀控制
uint8_t Get_AIR_INLET(void);                    // 进气电磁阀状态获取

void    AIR_ELEC_OUTLET_Ctrl(uint8_t new_ctrl); // 泄压电磁阀控制
uint8_t Get_AIR_ELEC_OUTLET(void);              // 泄压电磁阀状态获取

void    Ampere_Ctrl(uint8_t new_mode);      // 安培秒电磁阀模式控制
uint8_t Get_AIR_ELEC_AMPERE_Mode(void);     // 安培秒电磁阀模式获取
uint8_t Get_AIR_ELEC_AMPERE(void);          // 安培秒电磁阀状态获取

void    DC_OUT_Ctrl(uint8_t new_ctrl);      // 直流接触器控制
uint8_t Get_DC_OUT(void);                   // 直流接触器状态获取
/* 蜂鸣器 */
void BEEP_Ctrl(uint16_t delay);
void FIRE_Ctrl(uint8_t new_mode, uint8_t Cnt);
uint8_t Get_FIRE(void);                     // 点火器状态
uint8_t Get_FIRE_Mode(void);                // 点火器模式


void gpio_ctrl_thread_entry(void* p);

#endif /* APPLICATIONS_APP_GPIO_CTRL_H_ */
