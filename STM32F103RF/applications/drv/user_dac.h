/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-14     IP155       the first version
 */
#ifndef APPLICATIONS_DRV_USER_DAC_H_
#define APPLICATIONS_DRV_USER_DAC_H_

#include "drv_common.h"

void MX_DAC_Init(void);
void DAC_SetValue(uint16_t AD);

#endif /* APPLICATIONS_DRV_USER_DAC_H_ */
