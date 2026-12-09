/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-28     IP155       the first version
 */
#include "fault_cfg.h"

#include "AB_check.h"
#include "user_ex_flash_mgmt.h"
#include "user_flash.h"
#include "sys.h"
#include "event_deal.h"
#include "user_modbus.h"
#include "user_common.h"

#define DBG_TAG "fault"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>

#define func_ctu_read       flash_read
#define func_ctu_write      flash_write

struct Fault_Cfg_Str Fault_Cfg = {0};


void Fault_Cfg_reset(void)
{
    Fault_Cfg.func_reformer_h_warn1     = 1;    // 重整器超温1级告警投退
    Fault_Cfg.set_reformer_h_warn1      = 45000;// 重整器超温1级告警定值
    Fault_Cfg.time_reformer_h_warn1     = 30;   // 重整器超温1级告警时间定值，30s
    Fault_Cfg.ko_reformer_h_warn1       = 0;    // 重整器超温1级告警开出
    Fault_Cfg.func_reformer_h_fault2    = 1;    // 重整器超温2级故障投退
    Fault_Cfg.set_reformer_h_fault2     = 50000;// 重整器超温2级故障定值
    Fault_Cfg.time_reformer_h_fault2    = 30;   // 重整器超温2级故障时间定值
    Fault_Cfg.ko_reformer_h_fault2      = 0;    // 重整器超温2级故障开出

    Fault_Cfg.func_reformer_l_warn1     = 1;    // 重整器低温1级告警投退
    Fault_Cfg.set_reformer_l_warn1      = 23000;// 重整器低温1级告警定值
    Fault_Cfg.time_reformer_l_warn1     = 30;   // 重整器低温1级告警时间定值，30s
    Fault_Cfg.ko_reformer_l_warn1       = 0;    // 重整器低温1级告警开出
    Fault_Cfg.func_reformer_l_fault2    = 1;    // 重整器低温2级故障投退
    Fault_Cfg.set_reformer_l_fault2     = 18000;// 重整器低温2级故障定值
    Fault_Cfg.time_reformer_l_fault2    = 30;   // 重整器低温2级故障时间定值
    Fault_Cfg.ko_reformer_l_fault2      = 0;    // 重整器低温2级故障开出

    Fault_Cfg.func_int_tank_l_warn1     = 1;    // 内置水箱液位低1级告警投退
    Fault_Cfg.set_int_tank_l_warn1      = 60;   // 内置水箱液位低1级告警定值
    Fault_Cfg.time_int_tank_l_warn1     = 30;   // 内置水箱液位低1级告警时间定值，30s
    Fault_Cfg.ko_int_tank_l_warn1       = 0;    // 内置水箱液位低1级告警开出
    Fault_Cfg.func_int_tank_l_fault2    = 1;    // 内置水箱液位低2级故障投退
    Fault_Cfg.set_int_tank_l_fault2     = 30;   // 内置水箱液位低2级故障定值
    Fault_Cfg.time_int_tank_l_fault2    = 30;   // 内置水箱液位低2级故障时间定值
    Fault_Cfg.ko_int_tank_l_fault2      = 0;    // 内置水箱液位低2级故障开出

    Fault_Cfg.func_pump_pressure_warn1  = 1;    // 液压高1级告警投退
    Fault_Cfg.set_pump_pressure_warn1   = 150;  // 液压高1级告警定值
    Fault_Cfg.time_pump_pressure_warn1  = 300;  // 液压高1级告警时间定值，300ms
    Fault_Cfg.ko_pump_pressure_warn1    = 0;    // 液压高1级告警开出
    Fault_Cfg.func_pump_pressure_fault2 = 1;    // 液压高2级故障投退
    Fault_Cfg.set_pump_pressure_fault2  = 170;  // 液压高2级故障定值
    Fault_Cfg.time_pump_pressure_fault2 = 300;  // 液压高2级故障时间定值
    Fault_Cfg.ko_pump_pressure_fault2   = 0;    // 液压高2级故障开出

    Fault_Cfg.func_hydrogen_pressure_h_warn1    = 1;    // 氢气气压高1级告警投退
    Fault_Cfg.set_hydrogen_pressure_h_warn1     = 600;  // 氢气气压高1级告警定值
    Fault_Cfg.time_hydrogen_pressure_h_warn1    = 60;   // 氢气气压高1级告警时间定值;60ms
    Fault_Cfg.ko_hydrogen_pressure_h_warn1      = 0;    // 氢气气压高1级告警开出
    Fault_Cfg.func_hydrogen_pressure_h_fault2   = 1;    // 氢气气压高2级故障投退
    Fault_Cfg.set_hydrogen_pressure_h_fault2    = 700;  // 氢气气压高2级故障定值
    Fault_Cfg.time_hydrogen_pressure_h_fault2   = 60;   // 氢气气压高2级故障时间定值
    Fault_Cfg.ko_hydrogen_pressure_h_fault2     = 0;    // 氢气气压高2级故障开出

    Fault_Cfg.func_hydrogen_pressure_l_warn1    = 1;    // 氢气气压低1级告警投退
    Fault_Cfg.set_hydrogen_pressure_l_warn1     = 450;  // 氢气气压低1级告警定值
    Fault_Cfg.time_hydrogen_pressure_l_warn1    = 60;   // 氢气气压低1级告警时间定值
    Fault_Cfg.ko_hydrogen_pressure_l_warn1      = 0;    // 氢气气压低1级告警开出
    Fault_Cfg.func_hydrogen_pressure_l_fault2   = 1;    // 氢气气压低2级故障投退
    Fault_Cfg.set_hydrogen_pressure_l_fault2    = 50;   // 氢气气压低2级故障定值
    Fault_Cfg.time_hydrogen_pressure_l_fault2   = 60;   // 氢气气压低2级故障时间定值
    Fault_Cfg.ko_hydrogen_pressure_l_fault2     = 0;    // 氢气气压低2级故障开出

    Fault_Cfg.func_elec_u_h_warn1       = 1;            // 电堆电压高1级告警投退
    Fault_Cfg.set_elec_u_h_warn1        = 5800;         // 电堆电压高1级告警定值
    Fault_Cfg.time_elec_u_h_warn1       = 3;            // 电堆电压高1级告警时间定值;3S
    Fault_Cfg.ko_elec_u_h_warn1         = 0;            // 电堆电压高1级告警开出
    Fault_Cfg.func_elec_u_h_fault2      = 1;            // 电堆电压高2级故障投退
    Fault_Cfg.set_elec_u_h_fault2       = 7200;         // 电堆电压高2级故障定值
    Fault_Cfg.time_elec_u_h_fault2      = 3;            // 电堆电压高2级故障时间定值
    Fault_Cfg.ko_elec_u_h_fault2        = 0;            // 电堆电压高2级故障开出

    Fault_Cfg.func_elec_u_l_warn1       = 1;            // 电堆电压低1级告警投退
    Fault_Cfg.set_elec_u_l_warn1        = 4500;         // 电堆电压低1级告警定值
    Fault_Cfg.time_elec_u_l_warn1       = 3;            // 电堆电压低1级告警时间定值
    Fault_Cfg.ko_elec_u_l_warn1         = 0;            // 电堆电压低1级告警开出
    Fault_Cfg.func_elec_u_l_fault2      = 1;            // 电堆电压低2级故障投退
    Fault_Cfg.set_elec_u_l_fault2       = 3600;         // 电堆电压低2级故障定值
    Fault_Cfg.time_elec_u_l_fault2      = 3;            // 电堆电压低2级故障时间定值
    Fault_Cfg.ko_elec_u_l_fault2        = 0;            // 电堆电压低2级故障开出

    Fault_Cfg.func_elec_temp1_h_warn1   = 1;            // 电堆超温1级告警投退
    Fault_Cfg.set_elec_temp1_h_warn1    = 5000;         // 电堆超温1级告警定值
    Fault_Cfg.time_elec_temp1_h_warn1   = 3;            // 电堆超温1级告警时间定值
    Fault_Cfg.ko_elec_temp1_h_warn1     = 0;            // 电堆超温1级告警开出
    Fault_Cfg.func_elec_temp1_h_fault2  = 1;            // 电堆超温2级故障投退
    Fault_Cfg.set_elec_temp1_h_fault2   = 650;          // 电堆超温2级故障定值
    Fault_Cfg.time_elec_temp1_h_fault2  = 3;            // 电堆超温2级故障时间定值
    Fault_Cfg.ko_elec_temp1_h_fault2    = 0;            // 电堆超温2级故障开出
    rt_kprintf("reset ctu cfg success\n");

}

void Fault_Cfg_save(void)
{
    AB_save(func_ctu_write, FAULT_CFG_ADDR_A, FAULT_CFG_ADDR_B, &Fault_Cfg, FAULT_CFG_VER, sizeof(Fault_Cfg), "Fault Cfg");
}
MSH_CMD_EXPORT(Fault_Cfg_save, Fault_Cfg_save);

//恢复默认值并保存
void Fault_Cfg_set_default(void)
{
    Fault_Cfg_reset();
    Fault_Cfg_save();
    post_cache_event(ETP_PARA_RESET, SET, RT_NULL);
}
MSH_CMD_EXPORT(Fault_Cfg_set_default, Fault_Cfg_set_default);

void fault_cfg_init(void)
{
    RT_ASSERT( sizeof(Fault_Cfg) < FAULT_CTU_MAX );

    int check_sta = 0;
    check_sta = AB_check(func_ctu_read, //读接口
                func_ctu_write,         //写接口
                FAULT_CFG_ADDR_A,       //A区地址
                FAULT_CFG_ADDR_B,       //B区地址
                &Fault_Cfg,             //数据内存
                sizeof(Fault_Cfg),      //数据大小
                "Fault Cfg ");          //描述

    if(0 == check_sta)
    {
        //执行参数升级功能
    }
    else
    {
        check_save_sta.check_fault_sta = 1;
        post_cache_event(ETP_VALUE_CHECK_ERROR, SET, RT_NULL);
        rt_memset(&Fault_Cfg, 0, sizeof(Fault_Cfg));
        Fault_Cfg_set_default();
    }
}


const Data_Str Fault_cfg_date[] =
{
{FUNC_REFORMER_H_WARN1,             &Fault_Cfg.func_reformer_h_warn1 ,          TYPE_U8 ,   _RW, 0, 1,      1,      "func_reformer_h_warn1" },
{SET_REFORMER_H_WARN1,              &Fault_Cfg.set_reformer_h_warn1  ,          TYPE_U16,   _RW, 0, 10000,  4500,   "set_reformer_h_warn1"  },
{TIME_REFORMER_H_WARN1,             &Fault_Cfg.time_reformer_h_warn1 ,          TYPE_U8 ,   _RW, 0, 600,    30,     "time_reformer_h_warn1" },
{KO_REFORMER_H_WARN1,               &Fault_Cfg.ko_reformer_h_warn1   ,          TYPE_U8 ,   _RW, 0, 2,      0,      "ko_reformer_h_warn1"   },
{FUNC_REFORMER_H_FAULT2,            &Fault_Cfg.func_reformer_h_fault2,          TYPE_U8 ,   _RW, 0, 1,      1,      "func_reformer_h_fault2"},
{SET_REFORMER_H_FAULT2,             &Fault_Cfg.set_reformer_h_fault2 ,          TYPE_U16,   _RW, 0, 10000,  5000,   "set_reformer_h_fault2" },
{TIME_REFORMER_H_FAULT2,            &Fault_Cfg.time_reformer_h_fault2,          TYPE_U8 ,   _RW, 0, 600,    30,     "time_reformer_h_fault2"},
{KO_REFORMER_H_FAULT2,              &Fault_Cfg.ko_reformer_h_fault2  ,          TYPE_U8 ,   _RW, 0, 2,      0,      "ko_reformer_h_fault2"  },

{FUNC_REFORMER_L_WARN1,             &Fault_Cfg.func_reformer_l_warn1 ,          TYPE_U8 ,   _RW, 0, 1    ,  1   ,   "func_reformer_l_warn1" },
{SET_REFORMER_L_WARN1,              &Fault_Cfg.set_reformer_l_warn1  ,          TYPE_U16,   _RW, 0, 10000,  2300,   "set_reformer_l_warn1"  },
{TIME_REFORMER_L_WARN1,             &Fault_Cfg.time_reformer_l_warn1 ,          TYPE_U8 ,   _RW, 0, 600  ,  30  ,   "time_reformer_l_warn1" },
{KO_REFORMER_L_WARN1,               &Fault_Cfg.ko_reformer_l_warn1   ,          TYPE_U8 ,   _RW, 0, 2    ,  0   ,   "ko_reformer_l_warn1"   },
{FUNC_REFORMER_L_FAULT2,            &Fault_Cfg.func_reformer_l_fault2,          TYPE_U8 ,   _RW, 0, 1    ,  1   ,   "func_reformer_l_fault2"},
{SET_REFORMER_L_FAULT2,             &Fault_Cfg.set_reformer_l_fault2 ,          TYPE_U16,   _RW, 0, 10000,  1800,   "set_reformer_l_fault2" },
{TIME_REFORMER_L_FAULT2,            &Fault_Cfg.time_reformer_l_fault2,          TYPE_U8 ,   _RW, 0, 600  ,  30  ,   "time_reformer_l_fault2"},
{KO_REFORMER_L_FAULT2,              &Fault_Cfg.ko_reformer_l_fault2  ,          TYPE_U8 ,   _RW, 0, 2    ,  0   ,   "ko_reformer_l_fault2"  },

{FUNC_INT_TANK_L_WARN1,             &Fault_Cfg.func_int_tank_l_warn1 ,          TYPE_U8 ,   _RW, 0, 1    ,  1   ,   "func_int_tank_l_warn1" },
{SET_INT_TANK_L_WARN1,              &Fault_Cfg.set_int_tank_l_warn1  ,          TYPE_U8 ,   _RW, 0, 1000 ,  300 ,   "set_int_tank_l_warn1"  },
{TIME_INT_TANK_L_WARN1,             &Fault_Cfg.time_int_tank_l_warn1 ,          TYPE_U8 ,   _RW, 0, 600  ,  30  ,   "time_int_tank_l_warn1" },
{KO_INT_TANK_L_WARN1,               &Fault_Cfg.ko_int_tank_l_warn1   ,          TYPE_U8 ,   _RW, 0, 2    ,  0   ,   "ko_int_tank_l_warn1"   },
{FUNC_INT_TANK_L_FAULT2,            &Fault_Cfg.func_int_tank_l_fault2,          TYPE_U8 ,   _RW, 0, 1    ,  1   ,   "func_int_tank_l_fault2"},
{SET_INT_TANK_L_FAULT2,             &Fault_Cfg.set_int_tank_l_fault2 ,          TYPE_U8 ,   _RW, 0, 1000 ,  15  ,   "set_int_tank_l_fault2" },
{TIME_INT_TANK_L_FAULT2,            &Fault_Cfg.time_int_tank_l_fault2,          TYPE_U8 ,   _RW, 0, 600  ,  30  ,   "time_int_tank_l_fault2"},
{KO_INT_TANK_L_FAULT2,              &Fault_Cfg.ko_int_tank_l_fault2  ,          TYPE_U8 ,   _RW, 0, 2    ,  0   ,   "ko_int_tank_l_fault2"  },

{FUNC_PUMP_PRESSURE_WARN1,          &Fault_Cfg.func_pump_pressure_warn1 ,       TYPE_U8 ,   _RW, 0, 1    ,  1   ,   "func_pump_pressure_warn1"  },
{SET_PUMP_PRESSURE_WARN1,           &Fault_Cfg.set_pump_pressure_warn1 ,       TYPE_U8 ,   _RW, 0, 200  ,  150 ,   "set_pump_pressure_warn1"   },
{TIME_PUMP_PRESSURE_WARN1,          &Fault_Cfg.time_pump_pressure_warn1 ,       TYPE_U16,   _RW, 0, 10000,  300 ,   "time_pump_pressure_warn1"  },
{KO_PUMP_PRESSURE_WARN1,            &Fault_Cfg.ko_pump_pressure_warn1   ,       TYPE_U8 ,   _RW, 0, 2    ,  0   ,   "ko_pump_pressure_warn1"    },
{FUNC_PUMP_PRESSURE_FAULT2,         &Fault_Cfg.func_pump_pressure_fault2,       TYPE_U8 ,   _RW, 0, 1    ,  1   ,   "func_pump_pressure_fault2" },
{SET_PUMP_PRESSURE_FAULT2,          &Fault_Cfg.set_pump_pressure_fault2 ,       TYPE_U8 ,   _RW, 0, 200  ,  150 ,   "set_pump_pressure_fault2"  },
{TIME_PUMP_PRESSURE_FAULT2,         &Fault_Cfg.time_pump_pressure_fault2,       TYPE_U16,   _RW, 0, 10000,  300 ,   "time_pump_pressure_fault2" },
{KO_PUMP_PRESSURE_FAULT2,           &Fault_Cfg.ko_pump_pressure_fault2  ,       TYPE_U8 ,   _RW, 0, 2    ,  0   ,   "ko_pump_pressure_fault2"   },

{FUNC_HYDROGEN_PRESSURE_H_WARN1,    &Fault_Cfg.func_hydrogen_pressure_h_warn1 , TYPE_U8 ,   _RW, 0, 1    ,  1   ,   "func_hydrogen_pressure_h_warn1"    },
{SET_HYDROGEN_PRESSURE_H_WARN1,     &Fault_Cfg.set_hydrogen_pressure_h_warn1  , TYPE_U16,   _RW, 0, 1000 ,  600 ,   "set_hydrogen_pressure_h_warn1"     },
{TIME_HYDROGEN_PRESSURE_H_WARN1,    &Fault_Cfg.time_hydrogen_pressure_h_warn1 , TYPE_U8 ,   _RW, 0, 250  ,  60  ,   "time_hydrogen_pressure_h_warn1"    },
{KO_HYDROGEN_PRESSURE_H_WARN1,      &Fault_Cfg.ko_hydrogen_pressure_h_warn1   , TYPE_U8 ,   _RW, 0, 2    ,  0   ,   "ko_hydrogen_pressure_h_warn1"      },
{FUNC_HYDROGEN_PRESSURE_H_FAULT2,   &Fault_Cfg.func_hydrogen_pressure_h_fault2, TYPE_U8 ,   _RW, 0, 1    ,  1   ,   "func_hydrogen_pressure_h_fault2"   },
{SET_HYDROGEN_PRESSURE_H_FAULT2,    &Fault_Cfg.set_hydrogen_pressure_h_fault2 , TYPE_U16,   _RW, 0, 1000 ,  700 ,   "set_hydrogen_pressure_h_fault2"    },
{TIME_HYDROGEN_PRESSURE_H_FAULT2,   &Fault_Cfg.time_hydrogen_pressure_h_fault2, TYPE_U8 ,   _RW, 0, 250  ,  60  ,   "time_hydrogen_pressure_h_fault2"   },
{KO_HYDROGEN_PRESSURE_H_FAULT2,     &Fault_Cfg.ko_hydrogen_pressure_h_fault2  , TYPE_U8 ,   _RW, 0, 2    ,  0   ,   "ko_hydrogen_pressure_h_fault2"     },

{FUNC_HYDROGEN_PRESSURE_L_WARN1,    &Fault_Cfg.func_hydrogen_pressure_l_warn1 , TYPE_U8 ,   _RW, 0, 1    ,  1   ,   "func_hydrogen_pressure_l_warn1"    },
{SET_HYDROGEN_PRESSURE_L_WARN1,     &Fault_Cfg.set_hydrogen_pressure_l_warn1  , TYPE_U16,   _RW, 0, 1000 ,  450 ,   "set_hydrogen_pressure_l_warn1"     },
{TIME_HYDROGEN_PRESSURE_L_WARN1,    &Fault_Cfg.time_hydrogen_pressure_l_warn1 , TYPE_U8 ,   _RW, 0, 250  ,  60  ,   "time_hydrogen_pressure_l_warn1"    },
{KO_HYDROGEN_PRESSURE_L_WARN1,      &Fault_Cfg.ko_hydrogen_pressure_l_warn1   , TYPE_U8 ,   _RW, 0, 2    ,  0   ,   "ko_hydrogen_pressure_l_warn1"      },
{FUNC_HYDROGEN_PRESSURE_L_FAULT2,   &Fault_Cfg.func_hydrogen_pressure_l_fault2, TYPE_U8 ,   _RW, 0, 1    ,  1   ,   "func_hydrogen_pressure_l_fault2"   },
{SET_HYDROGEN_PRESSURE_L_FAULT2,    &Fault_Cfg.set_hydrogen_pressure_l_fault2 , TYPE_U16,   _RW, 0, 1000 ,  50  ,   "set_hydrogen_pressure_l_fault2"    },
{TIME_HYDROGEN_PRESSURE_L_FAULT2,   &Fault_Cfg.time_hydrogen_pressure_l_fault2, TYPE_U8 ,   _RW, 0, 250  ,  60  ,   "time_hydrogen_pressure_l_fault2"   },
{KO_HYDROGEN_PRESSURE_L_FAULT2,     &Fault_Cfg.ko_hydrogen_pressure_l_fault2  , TYPE_U8 ,   _RW, 0, 2    ,  0   ,   "ko_hydrogen_pressure_l_fault2"     },

{FUNC_ELEC_U_H_WARN1,               &Fault_Cfg.func_elec_u_h_warn1 ,            TYPE_U8 ,   _RW, 0, 1    ,  1   ,   "func_elec_u_h_warn1"   },
{SET_ELEC_U_H_WARN1,                &Fault_Cfg.set_elec_u_h_warn1  ,            TYPE_U16,   _RW, 0, 1000 ,  580 ,   "set_elec_u_h_warn1"    },
{TIME_ELEC_U_H_WARN1,               &Fault_Cfg.time_elec_u_h_warn1 ,            TYPE_U8 ,   _RW, 0, 60   ,  3   ,   "time_elec_u_h_warn1"   },
{KO_ELEC_U_H_WARN1,                 &Fault_Cfg.ko_elec_u_h_warn1   ,            TYPE_U8 ,   _RW, 0, 2    ,  0   ,   "ko_elec_u_h_warn1"     },
{FUNC_ELEC_U_H_FAULT2,              &Fault_Cfg.func_elec_u_h_fault2,            TYPE_U8 ,   _RW, 0, 1    ,  1   ,   "func_elec_u_h_fault2"  },
{SET_ELEC_U_H_FAULT2,               &Fault_Cfg.set_elec_u_h_fault2 ,            TYPE_U16,   _RW, 0, 1000 ,  720 ,   "set_elec_u_h_fault2"   },
{TIME_ELEC_U_H_FAULT2,              &Fault_Cfg.time_elec_u_h_fault2,            TYPE_U8 ,   _RW, 0, 60   ,  3   ,   "time_elec_u_h_fault2"  },
{KO_ELEC_U_H_FAULT2,                &Fault_Cfg.ko_elec_u_h_fault2  ,            TYPE_U8 ,   _RW, 0, 2    ,  0   ,   "ko_elec_u_h_fault2"    },

{FUNC_ELEC_U_L_WARN1,               &Fault_Cfg.func_elec_u_l_warn1 ,            TYPE_U8 ,   _RW, 0, 1    ,  1   ,   "func_elec_u_l_warn1"   },
{SET_ELEC_U_L_WARN1,                &Fault_Cfg.set_elec_u_l_warn1  ,            TYPE_U16,   _RW, 0, 1000 ,  480 ,   "set_elec_u_l_warn1"    },
{TIME_ELEC_U_L_WARN1,               &Fault_Cfg.time_elec_u_l_warn1 ,            TYPE_U8 ,   _RW, 0, 60   ,  3   ,   "time_elec_u_l_warn1"   },
{KO_ELEC_U_L_WARN1,                 &Fault_Cfg.ko_elec_u_l_warn1   ,            TYPE_U8 ,   _RW, 0, 2    ,  0   ,   "ko_elec_u_l_warn1"     },
{FUNC_ELEC_U_L_FAULT2,              &Fault_Cfg.func_elec_u_l_fault2,            TYPE_U8 ,   _RW, 0, 1    ,  1   ,   "func_elec_u_l_fault2"  },
{SET_ELEC_U_L_FAULT2,               &Fault_Cfg.set_elec_u_l_fault2 ,            TYPE_U16,   _RW, 0, 1000 ,  360 ,   "set_elec_u_l_fault2"   },
{TIME_ELEC_U_L_FAULT2,              &Fault_Cfg.time_elec_u_l_fault2,            TYPE_U8 ,   _RW, 0, 60   ,  3   ,   "time_elec_u_l_fault2"  },
{KO_ELEC_U_L_FAULT2,                &Fault_Cfg.ko_elec_u_l_fault2  ,            TYPE_U8 ,   _RW, 0, 2    ,  0   ,   "ko_elec_u_l_fault2"    },

{FUNC_ELEC_TEMP1_H_WARN1,           &Fault_Cfg.func_elec_temp1_h_warn1 ,        TYPE_U8 ,   _RW, 0, 1    ,  1   ,   "func_elec_temp1_h_warn1"   },
{SET_ELEC_TEMP1_H_WARN1,            &Fault_Cfg.set_elec_temp1_h_warn1  ,        TYPE_U16,   _RW, 0, 1000 ,  600 ,   "set_elec_temp1_h_warn1"    },
{TIME_ELEC_TEMP1_H_WARN1,           &Fault_Cfg.time_elec_temp1_h_warn1 ,        TYPE_U8 ,   _RW, 0, 60   ,  3   ,   "time_elec_temp1_h_warn1"   },
{KO_ELEC_TEMP1_H_WARN1,             &Fault_Cfg.ko_elec_temp1_h_warn1   ,        TYPE_U8 ,   _RW, 0, 2    ,  0   ,   "ko_elec_temp1_h_warn1"     },
{FUNC_ELEC_TEMP1_H_FAULT2,          &Fault_Cfg.func_elec_temp1_h_fault2,        TYPE_U8 ,   _RW, 0, 1    ,  1   ,   "func_elec_temp1_h_fault2"  },
{SET_ELEC_TEMP1_H_FAULT2,           &Fault_Cfg.set_elec_temp1_h_fault2 ,        TYPE_U16,   _RW, 0, 1000 ,  650 ,   "set_elec_temp1_h_fault2"   },
{TIME_ELEC_TEMP1_H_FAULT2,          &Fault_Cfg.time_elec_temp1_h_fault2,        TYPE_U8 ,   _RW, 0, 60   ,  3   ,   "time_elec_temp1_h_fault2"  },
{KO_ELEC_TEMP1_H_FAULT2,            &Fault_Cfg.ko_elec_temp1_h_fault2  ,        TYPE_U8 ,   _RW, 0, 2    ,  0   ,   "ko_elec_temp1_h_fault2"    },
};

uint8_t fault_cfg_search(uint16_t* ctu_idx,uint32_t addr)
{
    uint32_t i = 0;
    while(i < countof(Fault_cfg_date))
    {
        if(Fault_cfg_date[i].modbus_idx == addr)
        {
            *ctu_idx = i;
            return RT_EOK;
        }
        else
        {
            i++;
        }
    }
//    LOG_W("Find data form ctu cfg data center failed! Try again. modbus_idx=%d", addr);
    return RT_ERROR;
}

uint8_t get_fault_cfg_modbus_size(uint8_t* byte_num,uint16_t modbus_idx)
{
    uint8_t status = 9;
    uint16_t ctu_idx = -1;
    status = fault_cfg_search(&ctu_idx, modbus_idx);
    if(status == RT_ERROR) return RT_ERROR;
    *byte_num = GetDataByteFromType(Fault_cfg_date[ctu_idx].data_Type);
    return RT_EOK;
}

//通过点号，将数据写入参数数据中心
rt_err_t set_fault_cfg(uint16_t modbus_idx, int32_t val)
{
    uint16_t i = 0;
    uint8_t status = 9;

    status = fault_cfg_search(&i,modbus_idx);
    if(RT_ERROR == status) return status;

    if((Fault_cfg_date[i].r_w != _RW) && (Fault_cfg_date[i].r_w != _W))
    {
        LOG_E("The address can not write.");
        return RT_ERROR;
    }
    if((val < Fault_cfg_date[i].min_val) || (Fault_cfg_date[i].max_val < val))
    {
        val = Fault_cfg_date[i].default_val;
    }
    SetDataFromAddr(Fault_cfg_date[i].data_Type, Fault_cfg_date[i].data_ptr, val);

    Fault_Cfg_save();
    return status;
}


