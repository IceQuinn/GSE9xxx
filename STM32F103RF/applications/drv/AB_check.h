/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2023-01-12     IP155       the first version
 */
#ifndef DRIVERS_USER_DRV_AB_CHECK_H_
#define DRIVERS_USER_DRV_AB_CHECK_H_

#include <stdint.h>

int AB_check(int (*read)(uint32_t, void *, uint32_t),
            int (*write)(uint32_t, void *, uint32_t),
            uint32_t a_addr,
            uint32_t b_addr,
            void *buf,
            uint32_t len,
            char *desc);

/* 通用AB区接口 */
int AB_save(int (*write)(uint32_t, void *, uint32_t),
            uint32_t a_addr,
            uint32_t b_addr,
            void *buf,
            uint32_t ver,
            uint32_t len,
            char *desc);

#endif /* DRIVERS_USER_DRV_AB_CHECK_H_ */
