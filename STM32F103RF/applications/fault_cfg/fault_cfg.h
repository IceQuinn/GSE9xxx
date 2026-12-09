/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-28     IP155       the first version
 */
#ifndef APPLICATIONS_FAULT_CFG_FAULT_CFG_H_
#define APPLICATIONS_FAULT_CFG_FAULT_CFG_H_

#include <stdint.h>
#include "drv_common.h"
#include "sys.h"

#define FAULT_CFG_VER        1       //配置参数版本号
#pragma pack(1)
struct Fault_Cfg_Str
{
    rcd_header head;
    uint8_t  func_reformer_h_warn1 ; // 重整器超温1级告警投退
    uint16_t set_reformer_h_warn1;   // 重整器超温1级告警定值
    uint8_t  time_reformer_h_warn1;  // 重整器超温1级告警时间定值，30s
    uint8_t  ko_reformer_h_warn1;    // 重整器超温1级告警开出
    uint8_t  func_reformer_h_fault2; // 重整器超温2级故障投退
    uint16_t set_reformer_h_fault2;  // 重整器超温2级故障定值
    uint8_t  time_reformer_h_fault2; // 重整器超温2级故障时间定值
    uint8_t  ko_reformer_h_fault2;   // 重整器超温2级故障开出

    uint8_t  func_reformer_l_warn1;  // 重整器低温1级告警投退
    uint16_t set_reformer_l_warn1;   // 重整器低温1级告警定值
    uint8_t  time_reformer_l_warn1;  // 重整器低温1级告警时间定值，30s
    uint8_t  ko_reformer_l_warn1;    // 重整器低温1级告警开出
    uint8_t  func_reformer_l_fault2; // 重整器低温2级故障投退
    uint16_t set_reformer_l_fault2;  // 重整器低温2级故障定值
    uint8_t  time_reformer_l_fault2; // 重整器低温2级故障时间定值
    uint8_t  ko_reformer_l_fault2;   // 重整器低温2级故障开出

    uint8_t  func_int_tank_l_warn1;  // 内置水箱液位低1级告警投退
    uint8_t  set_int_tank_l_warn1;   // 内置水箱液位低1级告警定值
    uint8_t  time_int_tank_l_warn1;  // 内置水箱液位低1级告警时间定值，30s
    uint8_t  ko_int_tank_l_warn1;    // 内置水箱液位低1级告警开出
    uint8_t  func_int_tank_l_fault2; // 内置水箱液位低2级故障投退
    uint8_t  set_int_tank_l_fault2;  // 内置水箱液位低2级故障定值
    uint8_t  time_int_tank_l_fault2; // 内置水箱液位低2级故障时间定值
    uint8_t  ko_int_tank_l_fault2;   // 内置水箱液位低2级故障开出

    uint8_t  func_pump_pressure_warn1;   // 液压高1级告警投退
    uint8_t  set_pump_pressure_warn1;    // 液压高1级告警定值
    uint16_t time_pump_pressure_warn1;   // 液压高1级告警时间定值，300ms
    uint8_t  ko_pump_pressure_warn1;     // 液压高1级告警开出
    uint8_t  func_pump_pressure_fault2;  // 液压高2级故障投退
    uint8_t  set_pump_pressure_fault2;   // 液压高2级故障定值
    uint16_t time_pump_pressure_fault2;  // 液压高2级故障时间定值
    uint8_t  ko_pump_pressure_fault2;    // 液压高2级故障开出

    uint8_t  func_hydrogen_pressure_h_warn1; // 氢气气压高1级告警投退
    uint16_t set_hydrogen_pressure_h_warn1;  // 氢气气压高1级告警定值
    uint8_t  time_hydrogen_pressure_h_warn1; // 氢气气压高1级告警时间定值;60ms
    uint8_t  ko_hydrogen_pressure_h_warn1;   // 氢气气压高1级告警开出
    uint8_t  func_hydrogen_pressure_h_fault2;// 氢气气压高2级故障投退
    uint16_t set_hydrogen_pressure_h_fault2; // 氢气气压高2级故障定值
    uint8_t  time_hydrogen_pressure_h_fault2;// 氢气气压高2级故障时间定值
    uint8_t  ko_hydrogen_pressure_h_fault2;  // 氢气气压高2级故障开出

    uint8_t  func_hydrogen_pressure_l_warn1; // 氢气气压低1级告警投退
    uint16_t set_hydrogen_pressure_l_warn1;  // 氢气气压低1级告警定值
    uint8_t  time_hydrogen_pressure_l_warn1; // 氢气气压低1级告警时间定值
    uint8_t  ko_hydrogen_pressure_l_warn1;   // 氢气气压低1级告警开出
    uint8_t  func_hydrogen_pressure_l_fault2;// 氢气气压低2级故障投退
    uint16_t set_hydrogen_pressure_l_fault2; // 氢气气压低2级故障定值
    uint8_t  time_hydrogen_pressure_l_fault2;// 氢气气压低2级故障时间定值
    uint8_t  ko_hydrogen_pressure_l_fault2;  // 氢气气压低2级故障开出

    uint8_t  func_elec_u_h_warn1;        // 电堆电压高1级告警投退
    uint16_t set_elec_u_h_warn1;         // 电堆电压高1级告警定值
    uint8_t  time_elec_u_h_warn1;        // 电堆电压高1级告警时间定值;3S
    uint8_t  ko_elec_u_h_warn1;          // 电堆电压高1级告警开出
    uint8_t  func_elec_u_h_fault2;       // 电堆电压高2级故障投退
    uint16_t set_elec_u_h_fault2;        // 电堆电压高2级故障定值
    uint8_t  time_elec_u_h_fault2;       // 电堆电压高2级故障时间定值
    uint8_t  ko_elec_u_h_fault2;         // 电堆电压高2级故障开出

    uint8_t  func_elec_u_l_warn1;        // 电堆电压低1级告警投退
    uint16_t set_elec_u_l_warn1;         // 电堆电压低1级告警定值
    uint8_t  time_elec_u_l_warn1;        // 电堆电压低1级告警时间定值
    uint8_t  ko_elec_u_l_warn1;          // 电堆电压低1级告警开出
    uint8_t  func_elec_u_l_fault2;       // 电堆电压低2级故障投退
    uint16_t set_elec_u_l_fault2;        // 电堆电压低2级故障定值
    uint8_t  time_elec_u_l_fault2;       // 电堆电压低2级故障时间定值
    uint8_t  ko_elec_u_l_fault2;         // 电堆电压低2级故障开出

    uint8_t  func_elec_temp1_h_warn1;    // 电堆超温1级告警投退
    uint16_t set_elec_temp1_h_warn1;     // 电堆超温1级告警定值
    uint8_t  time_elec_temp1_h_warn1;    // 电堆超温1级告警时间定值
    uint8_t  ko_elec_temp1_h_warn1;      // 电堆超温1级告警开出
    uint8_t  func_elec_temp1_h_fault2;   // 电堆超温2级故障投退
    uint16_t set_elec_temp1_h_fault2;    // 电堆超温2级故障定值
    uint8_t  time_elec_temp1_h_fault2;   // 电堆超温2级故障时间定值
    uint8_t  ko_elec_temp1_h_fault2;     // 电堆超温2级故障开出
};



extern struct Fault_Cfg_Str Fault_Cfg;

#pragma pack()

void fault_cfg_init(void);

uint8_t get_fault_cfg_modbus_size(uint8_t* byte_num,uint16_t modbus_idx);
//通过点号，将数据写入参数数据中心
rt_err_t set_fault_cfg(uint16_t modbus_idx, int32_t val);

#endif /* APPLICATIONS_FAULT_CFG_FAULT_CFG_H_ */
