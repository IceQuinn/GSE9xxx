/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-09-06     IP155       the first version
 */
#ifndef APPLICATIONS_WATER_HEATER_NANO_CH3OH_PUMP_CTRL_H_
#define APPLICATIONS_WATER_HEATER_NANO_CH3OH_PUMP_CTRL_H_

#include "drv_common.h"
#include "sys.h"


#define CH3OH_CFG_VER   1
#pragma pack(1) //一字节对齐
/* Ver:1
 *
 *  */
struct CH3OH_Cfg_Str
{
    rcd_header hdr;

    uint32_t CH3OH_Used_Min;    // 每分钟甲醇使用量，单位g
    uint32_t CH3OH_Used;        // 甲醇总使用量，单位g
    uint32_t CH3OH_Used_Time;    // 甲醇泵使用时间
    uint32_t Start_Pump_Rate;   // 启动时甲醇泵泵控
    uint32_t Start_Pemp_Wait;   // 打开甲醇泵后等多久开启水泵
};

extern struct CH3OH_Cfg_Str CH3OH_cfg;

#pragma pack()

void CH3OH_Pump_Pwr_Ctrl(uint8_t new_ctrl);
void CH3OH_Pump_Speed_Ctrl(uint16_t rate);


void CH3OH_Para_save(void);

void CH3OH_Used_Thread(void *Para);


#endif /* APPLICATIONS_WATER_HEATER_NANO_CH3OH_PUMP_CTRL_H_ */
