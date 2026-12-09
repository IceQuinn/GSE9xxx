/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-16     IP155       the first version
 */
#include "Fault_Rescue.h"
#include "fault_logic.h"
#include "Pump_Ctrl.h"
#include "Oxygen_Fan_Ctrl.h"
#include "main_func.h"
#include "gpio_ctrl.h"

struct Fault_Status_Str Last_Fault_Status = {0};



void Engine_Idle_Fault_Rescue(void)
{
    // 重整器超温1级告警
    if(Fault_Status.reformer_h_warn1 > Last_Fault_Status.reformer_h_warn1)
    {
        if(100 != Get_Oxygen_Fan_Speed())
        {
            Oxygen_Fan_Ctrl(100);
        }
        PUMP_Speed_Ctrl(Get_Pump_Ctrl_Val() - 2);   // 减少泵控
    }
    Last_Fault_Status.reformer_h_warn1 = Fault_Status.reformer_h_warn1;
    // 液压高1级告警
    if(Fault_Status.pump_pressure_warn1 > Last_Fault_Status.pump_pressure_warn1)
    {
        PUMP_Speed_Ctrl(Get_Pump_Ctrl_Val() - 2);
    }
    Last_Fault_Status.pump_pressure_warn1 = Fault_Status.pump_pressure_warn1;
    // 氢气气压高1级告警
    if(Fault_Status.hydrogen_pressure_h_warn1 > Last_Fault_Status.hydrogen_pressure_h_warn1)
    {
        AIR_ELEC_OUTLET_Ctrl(SET);
//        rt_thread_mdelay(1000);
//        AIR_ELEC_OUTLET_Ctrl(RESET);
    }
    Last_Fault_Status.hydrogen_pressure_h_warn1 = Fault_Status.hydrogen_pressure_h_warn1;

    // 电堆电压过压1级告警
    if(Fault_Status.Elec_u_h_warn1 > Last_Fault_Status.Elec_u_h_warn1)
    {
        Ampere_Ctrl(AMPERE_6S_CTRL);
    }
    // 电堆电压过压1级告警 复归
    else if(Fault_Status.Elec_u_h_warn1 < Last_Fault_Status.Elec_u_h_warn1)
    {
        Ampere_Ctrl(AMPERE_12S_CTRL);
    }
    Last_Fault_Status.Elec_u_h_warn1 = Fault_Status.Elec_u_h_warn1;


    // 电堆超温1级告警
    if(Fault_Status.Elec_temp1_h_warn1 > Last_Fault_Status.Elec_temp1_h_warn1)
    {
    }
    // 电堆超温1级告警 复归
    else if(Fault_Status.Elec_temp1_h_warn1 < Last_Fault_Status.Elec_temp1_h_warn1)
    {

    }
    Last_Fault_Status.Elec_temp1_h_warn1 = Fault_Status.Elec_temp1_h_warn1;



    // 2级故障执行停机
    if(   Fault_Status.reformer_h_fault2 || Fault_Status.reformer_l_fault2
       || Fault_Status.int_tank_l_fault2
       || Fault_Status.pump_pressure_fault2
       || Fault_Status.hydrogen_pressure_h_fault2 || Fault_Status.hydrogen_pressure_l_fault2
       || Fault_Status.Elec_u_h_fault2 || Fault_Status.Elec_u_l_fault2
       || Fault_Status.Elec_temp1_h_fault2)
    {
        Stop_Engine();
    }




}

void Engine_Start_Fault_Rescue(void)
{

}

void Engine_Running_Fault_Rescue(void)
{

}


void Fault_rescue_thread_entry(void* p)
{
    while(1)
    {
        switch (engine_sta)
        {
            case ENGINE_STA_IDLE:
                Engine_Idle_Fault_Rescue();
                break;
            case ENGINE_STA_START:
                Engine_Start_Fault_Rescue();
                break;
            case ENGINE_STA_RUNNING:
                Engine_Running_Fault_Rescue();
                break;
            case ENGINE_STA_CLOSING:

                break;
            default:
                break;
        }
        rt_thread_mdelay(10);
    }
}
