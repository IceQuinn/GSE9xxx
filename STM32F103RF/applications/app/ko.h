/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-03     IP155       the first version
 */
#ifndef APPLICATIONS_APP_KO_H_
#define APPLICATIONS_APP_KO_H_

#include <drv_common.h>

enum {
    KO1_NO,
    KO2_NO,
    KO_NO_MAX,
};

rt_err_t KO_GPIO_Init(void);

void Set_KO(uint8_t KOx);

void Set_KO_N(uint8_t KOx, uint8_t Val);

#endif /* APPLICATIONS_APP_KO_H_ */
