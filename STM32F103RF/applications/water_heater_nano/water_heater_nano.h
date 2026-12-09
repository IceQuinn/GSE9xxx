/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-09-05     IP155       the first version
 */
#ifndef APPLICATIONS_WATER_HEATER_NANO_WATER_HEATER_NANO_H_
#define APPLICATIONS_WATER_HEATER_NANO_WATER_HEATER_NANO_H_

void Water_Heater_Nano_Thread(void *Para);
void WHN_Pwr_Ctrl(uint8_t New_Ctrl);

uint8_t Get_WHN_Sta(void);

#endif /* APPLICATIONS_WATER_HEATER_NANO_WATER_HEATER_NANO_H_ */
