/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-08-14     IP155       the first version
 */
#include "elec_temp_mgmt.h"
#include "adc_get.h"
#include "Pile_Fan_Ctrl.h"
#include "main_func.h"

// 温度控制在: 电流*0.53+26 比较合适
// 电流单位0.01A, 温度单位0.1, 比较公式: Sample_Vals.Elec_Temp/10 > (Sample_Vals.Elec_I*0.53/100+26)
// 调整后公式：Sample_Vals.Elec_Temp*100 > (Sample_Vals.Elec_I*0.53+2600)
// 温度超过理论温度的10%才进行风速控制：Sample_Vals.Elec_Temp*100 > (Sample_Vals.Elec_I*0.583+2860)
// 温度低于理论温度的20%才进行风扇减速：Sample_Vals.Elec_Temp*100 < (Sample_Vals.Elec_I*0.424+2080)

//暂定默认转速是20
void Elec_Temp_Mgmt_Running(void)
{
    if(Sample_Vals.Elec_I > 0)
    {
        if(Sample_Vals.Elec_Temp*100 > (Sample_Vals.Elec_I*0.583+2860))
        {
            if(Get_Pile_Fan_Speed() + 1 <= 100)
                PILE_Fan_Ctrl(Get_Pile_Fan_Speed() + 1);
        }
        else if (Sample_Vals.Elec_Temp*100 < (Sample_Vals.Elec_I*0.424+2080))
        {
            if(0 <= Get_Pile_Fan_Speed())
                PILE_Fan_Ctrl(Get_Pile_Fan_Speed() - 1);
        }
    }
}

void Elec_Temp_Mgmt_Stopping(void)
{
    if(Sample_Vals.Elec_Temp*100 > (Sample_Vals.Elec_I*0.583+2860))
    {
        if(Get_Pile_Fan_Speed() + 1 <= 100)
            PILE_Fan_Ctrl(Get_Pile_Fan_Speed() + 1);
    }
    else if (Sample_Vals.Elec_Temp*100 < (Sample_Vals.Elec_I*0.424+2080))
    {
        if(0 <= Get_Pile_Fan_Speed())
            PILE_Fan_Ctrl(Get_Pile_Fan_Speed() - 1);
    }
}




void Elec_Temp_Mgmt_Thread(void *Para)
{
    while(1)
    {
        switch (engine_sta)
        {
            case ENGINE_STA_IDLE:
                break;
            case ENGINE_STA_START:
//                PILE_Fan_Ctrl(20);  // 离心风机默认20的转速
                break;
            case ENGINE_STA_RUNNING:
                Elec_Temp_Mgmt_Running();
                break;
            case ENGINE_STA_CLOSING:
                Elec_Temp_Mgmt_Stopping();
                break;
            default:
                break;
        }
        rt_thread_mdelay(1000);
    }
}
