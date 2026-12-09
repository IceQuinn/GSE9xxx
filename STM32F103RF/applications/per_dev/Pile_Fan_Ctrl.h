/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-16     IP155       the first version
 */
#ifndef APPLICATIONS_PER_DEV_PILE_FAN_CTRL_H_
#define APPLICATIONS_PER_DEV_PILE_FAN_CTRL_H_

#include "drv_common.h"

void    PILE_PWR_Ctrl(uint8_t Ctrl);    // 离心风机电源控制
uint8_t Get_PILE_PWR(void);             // 离心风机电源状态获取

void    PILE_Fan_Ctrl(uint8_t rate);    // 离心风机速度控制
uint8_t Get_Pile_Fan_Speed(void);       // 离心风机控制速度获取


void PILE_Init(void);

#endif /* APPLICATIONS_PER_DEV_PILE_FAN_CTRL_H_ */
