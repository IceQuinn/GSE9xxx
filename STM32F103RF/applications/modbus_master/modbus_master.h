/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-09-04     IP155       the first version
 */
#ifndef APPLICATIONS_MODBUS_MASTER_MODBUS_MASTER_H_
#define APPLICATIONS_MODBUS_MASTER_MODBUS_MASTER_H_

int8_t Modbus_Master_Init(void);

void Modbus_Master_Thread(void *parameter);


#endif /* APPLICATIONS_MODBUS_MASTER_MODBUS_MASTER_H_ */
