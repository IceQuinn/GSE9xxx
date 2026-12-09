/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-18     IP155       the first version
 */
#ifndef DRIVERS_USER_DRV_USER_FLASH_H_
#define DRIVERS_USER_DRV_USER_FLASH_H_

#include "drv_common.h"

extern struct rt_mutex flash_handle;     //操作FLASH互斥量，同时只能有一个位置调用

void flash_init(void);

int flash_erase(uint32_t flashaddr, uint32_t len);
int flash_write(uint32_t flashaddr, void* data, uint32_t len);
int flash_write_without_erase(uint32_t flashaddr, void* data, uint32_t len);
int flash_read(uint32_t flashaddr, void* data, uint32_t len);

#endif /* DRIVERS_USER_DRV_USER_FLASH_H_ */
