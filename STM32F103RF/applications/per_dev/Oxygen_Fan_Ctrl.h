/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-08     IP155       the first version
 */
#ifndef APPLICATIONS_PER_DEV_OXYGEN_FAN_CTRL_H_
#define APPLICATIONS_PER_DEV_OXYGEN_FAN_CTRL_H_

#include <drv_common.h>

void    OXYGEN_PWR_Ctrl(uint8_t Ctrl);  // 制氧风机电源控制
uint8_t Get_OXYGEN_PWR(void);           // 制氧风机电源状态获取

void    Oxygen_Fan_Ctrl(uint8_t rate);  // 制氧风机速度控制
uint8_t Get_Oxygen_Fan_Speed(void);     // 制氧风机控制速度获取

void OXYGEN_Init(void);

#endif /* APPLICATIONS_PER_DEV_OXYGEN_FAN_CTRL_H_ */
