/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-18     IP155       the first version
 */
#ifndef DRIVERS_USER_DRV_USER_HW_CRC32_H_
#define DRIVERS_USER_DRV_USER_HW_CRC32_H_

#include "drv_common.h"


uint32_t crc32_calc(uint32_t* pBuffer, uint32_t BufferLength);

#endif /* DRIVERS_USER_DRV_USER_HW_CRC32_H_ */
