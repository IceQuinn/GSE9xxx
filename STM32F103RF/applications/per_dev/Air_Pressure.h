/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-10     IP155       the first version
 */
#ifndef APPLICATIONS_PER_DEV_AIR_PRESSURE_H_
#define APPLICATIONS_PER_DEV_AIR_PRESSURE_H_

#include "drv_common.h"

struct Air_Pressure_Str
{
    uint32_t Pressure_Relief_Cnt;   // 泄压次数
};
extern struct Air_Pressure_Str Air_Pressure;

void Air_Pressure_Init(void);

#endif /* APPLICATIONS_PER_DEV_AIR_PRESSURE_H_ */
