/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-28     IP155       the first version
 */
#ifndef APPLICATIONS_APP_FAULT_LOGIC_H_
#define APPLICATIONS_APP_FAULT_LOGIC_H_

#include <stdint.h>

struct Fault_Status_Str
{
    union
    {
        uint16_t Signal_Bits1;
        struct
        {
            uint16_t Burn_Temp_UP_1_Fail        :1; //重整器1阶段升温失败
            uint16_t Burn_Temp_UP_2_Fail        :1; //重整器2阶段升温失败
            uint16_t Air_Pressure_UP_Fail       :1; //启动时氢气气压上升失败
            uint16_t Elec_U_UP_Fail             :1; //启动时电堆电压上升失败
            uint16_t Fire_Status                :1; //点火器工作状态
            uint16_t Fire_On_Fail               :1; //点火失败
            uint16_t reformer_h_warn1           :1; //重整器超温1级告警
            uint16_t reformer_h_fault2          :1; //重整器超温2级故障
            uint16_t reformer_l_warn1           :1; //重整器低温1级告警
            uint16_t reformer_l_fault2          :1; //重整器低温2级故障
            uint16_t Oxygen_Fan_Status          :1; //重整器供氧风机状态
            uint16_t int_tank_l_warn1           :1; //内置水箱燃料1级告警
            uint16_t int_tank_l_fault2          :1; //内置水箱燃料2级故障
            uint16_t pump_pressure_warn1        :1; //液压高1级告警
            uint16_t pump_pressure_fault2       :1; //液压高2级故障
            uint16_t hydrogen_pressure_h_warn1  :1; //氢气气压高1级告警
        };
    };

    union
    {
        uint16_t Signal_Bits2;
        struct
        {
            uint16_t hydrogen_pressure_h_fault2 :1; //氢气气压高2级故障
            uint16_t hydrogen_pressure_l_warn1  :1; //氢气气压低1级告警
            uint16_t hydrogen_pressure_l_fault2 :1; //氢气气压低2级故障
            uint16_t Air_Escape                 :1; //气体泄露
            uint16_t Engine_Idle                :1; //待机
            uint16_t Burn_Reasy                 :1; //加热准备
            uint16_t Cold_Burn                  :1; //冷加热阶段
            uint16_t Engine_Start               :1; //启动
            uint16_t Engine_Running             :1; //运行
            uint16_t Waring                     :1; //报警
            uint16_t Engine_Closing             :1; //关机中
            uint16_t Engine_Close               :1; //关机
            uint16_t Elec_Fan_Status            :1; //电堆制氧风机状态
            uint16_t Elec_u_h_warn1             :1; //电堆电压过压1级告警
            uint16_t Elec_u_h_fault2            :1; //电堆电压过压2级故障
            uint16_t Elec_u_l_warn1             :1; //电堆电压欠压1级告警
        };
    };

    union
    {
        uint16_t Signal_Bits3;
        struct
        {
            uint16_t Elec_u_l_fault2            :1; //电堆电压欠压2级故障
            uint16_t Elec_I_Over                :1; //电堆过流
            uint16_t Elec_temp1_h_warn1         :1; //电堆超温1级告警
            uint16_t Elec_temp1_h_fault2        :1; //电堆超温2级故障
            uint16_t DC_Out_Status              :1; //直流接触器状态
            uint16_t reserve                    :11;// 保留
        };
    };
};

extern struct Fault_Status_Str Fault_Status;


void Fault_Logic_thread_entry(void* p);

#endif /* APPLICATIONS_APP_FAULT_LOGIC_H_ */
