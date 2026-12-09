/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-08     IP155       the first version
 */
#ifndef APPLICATIONS_PER_DEV_PUMP_CTRL_H_
#define APPLICATIONS_PER_DEV_PUMP_CTRL_H_

#include <drv_common.h>

void    PUMP_PWM_Ctrl_Entry(void);
void    PUMP_PWR_Ctrl(uint8_t Ctrl);    /* 水泵电源控制 */
uint8_t Get_Pump_Pwr(void);             /* 获取水泵电源状态 */

void    PUMP_Speed_Ctrl(uint16_t rate);  /* 水泵速度控制 */
uint16_t Get_Pump_Ctrl_Val(void);       /* 获取控制数值 */

uint8_t Get_Pump_Feedback(void);        /* 获取水泵反馈速度 */


// 泵初始化
void Pump_Init(void);

#endif /* APPLICATIONS_PER_DEV_PUMP_CTRL_H_ */
