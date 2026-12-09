/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-28     IP155       the first version
 */
#include "fault_logic.h"
#include "adc_get.h"
#include "fault_cfg.h"
#include <stddef.h>
#include <stdbool.h>
#include <drv_common.h>

#include "event_deal.h"
#include "ko.h"
#include "main_func.h"


struct Fault_Status_Str Fault_Status = {0};


uint8_t KO_Set_Flg[KO_NO_MAX] = {0};
uint8_t KO_Reset_Flg[KO_NO_MAX] = {0};

enum LOGIC_STAT
{
    LOGIC_OFF = 0,
    LOGIC_ON = 1,
};
enum RESULT_CODE
{
    RSL_OK,
    RSL_INVALID_PARA = 1,
};

//延时动作
int Inst_DeferredAction(uint8_t act_in, uint8_t* act_out, uint32_t* tick, uint32_t deferredtime)
{
    if(NULL == act_out || NULL == tick)
    {
        return RSL_INVALID_PARA;
    }
    if(LOGIC_ON == act_in)
    {
        if((rt_tick_get()-(*tick)) >= deferredtime)
        {
            *act_out = LOGIC_ON;
        }
    }
    else
    {
        *tick = rt_tick_get();
        *act_out = LOGIC_OFF;

    }
    return RSL_OK;
}

bool chkLogic( uint8_t byVal )
{
    if ( LOGIC_OFF == byVal )
    {
        return false;
    }
    return true;
}
//非门
int NotLogic( uint8_t* o_pbyVal, uint8_t* i_pbyVal )
{
    if ( NULL == i_pbyVal || NULL == o_pbyVal )
    {
        return RSL_INVALID_PARA;
    }

    *o_pbyVal = chkLogic(*i_pbyVal) ? 0 : 1;
    return RSL_OK;
}
//或门
int OrLogic( uint8_t* o_pbyV, uint8_t* i_pbyV1, uint8_t* i_pbyV2 )
{
    if ( (NULL == o_pbyV) || (NULL == i_pbyV1) || (NULL == i_pbyV2) )
    {
        return RSL_INVALID_PARA;
    }

    *o_pbyV = ((*i_pbyV1) || (*i_pbyV2)) ? 1: 0;
    return RSL_OK;
}
//或非门
int NotOrLogic( uint8_t* o_pbyV, uint8_t* i_pbyV1, uint8_t* i_pbyV2 )
{
    int nRet = OrLogic( o_pbyV, i_pbyV1, i_pbyV2 );
    if ( RSL_OK != nRet )
    {
        return nRet;
    }
    return NotLogic( o_pbyV, o_pbyV );
}
//SR锁存器
//一般只使用参数1(o_pbySet)作为输出
int SRlatchLogic( uint8_t* o_pbySet, uint8_t* i_pbySet, uint8_t* i_pbyReset )
{
    uint8_t tmpSet = LOGIC_OFF;
    int nRet = NotOrLogic( &tmpSet, i_pbySet, o_pbySet );
    if ( RSL_OK != nRet )
    {
        return nRet;
    }
    nRet = NotOrLogic( o_pbySet, i_pbyReset, &tmpSet );
    if ( RSL_OK != nRet )
    {
        return nRet;
    }
    return RSL_OK;
}

struct Fault_Str
{
    int32_t  Temp   ;   // 实时值
    uint8_t  Func   ;   // 投退
    uint8_t  Set    ;   // 触发判断结果
    uint8_t  Reset  ;   // 触发返回结果
    uint32_t Time   ;   // 时间定值
    uint8_t  Status ;   // 状态
    uint8_t  KO     ;   // 开出

    uint8_t  delay_y;   // 延时输出
    uint32_t tick;

    uint8_t Event   ;   //事件
};
rt_err_t Fault_Comm_Check(struct Fault_Str *Ptr_Fault_Str)
{
    int16_t  Temp = Ptr_Fault_Str->Temp;

    uint8_t  Func   = Ptr_Fault_Str->Func;  // 投退
    uint16_t Set    = Ptr_Fault_Str->Set;   // 定值
    uint16_t Reset  = Ptr_Fault_Str->Reset; // 返回定值
    uint32_t Time   = Ptr_Fault_Str->Time;  // 时间定值
    uint8_t  Status = Ptr_Fault_Str->Status;// 状态
    uint8_t  KO     = Ptr_Fault_Str->KO;    //开出

    uint8_t Event   = Ptr_Fault_Str->Event;

    uint8_t  delay_x      = 0;
    uint8_t  *Ptr_Delay_Y = &Ptr_Fault_Str->delay_y;
    uint32_t *Ptr_Tick    = &Ptr_Fault_Str->tick;

    delay_x =  Set && Func;

    Inst_DeferredAction(delay_x, Ptr_Delay_Y, Ptr_Tick, Time);

    uint8_t sr_s = 0;
    uint8_t sr_r = 0;
    uint8_t sr_out = 0;

    sr_s = *Ptr_Delay_Y;
    sr_r =  Reset || (!Func);

    SRlatchLogic(&sr_out, &sr_s, &sr_r);

    if(sr_out)
    {
        // 告警
        if(1 != Status)
        {
            Status = 1;
            EVT_ACT_VAL act_vals = {0};
            act_vals.act_v1 = Temp;
            post_cache_event(Event, SET, &act_vals);
            if(KO > 0)
            {
                KO_Set_Flg[KO - 1] |= 1;
            }
        }
    }
    else
    {
        // 复归
        if(0 != Status)
        {
            Status = 0;
            EVT_ACT_VAL act_vals = {0};
            act_vals.act_v1 = Temp;
            post_cache_event(Event, RESET, &act_vals);
            if(KO > 0)
            {
                KO_Reset_Flg[KO - 1] |= 1;
            }
        }
    }
    return Status;
}


// 重整器超温1级告警
struct Fault_Str Reformer_H_Warm1_Str;
void Reformer_H_Warm1(void)
{
    Reformer_H_Warm1_Str.Temp   = Sample_Vals.Burn_Temp;
    Reformer_H_Warm1_Str.Func   = Fault_Cfg.func_reformer_h_warn1;      // 重整器超温1级告警投退
    Reformer_H_Warm1_Str.Set    = Fault_Cfg.set_reformer_h_warn1     < Reformer_H_Warm1_Str.Temp;// 重整器超温1级告警 触发判断结果
    Reformer_H_Warm1_Str.Reset  = Fault_Cfg.set_reformer_h_warn1*0.9 > Reformer_H_Warm1_Str.Temp;// 重整器超温1级告警 触发返回结果
    Reformer_H_Warm1_Str.Time   = Fault_Cfg.time_reformer_h_warn1*1000; // 重整器超温1级告警时间定值，30s
    Reformer_H_Warm1_Str.Status = Fault_Status.reformer_h_warn1;        // 重整器超温1级告警状态
    Reformer_H_Warm1_Str.KO     = Fault_Cfg.ko_reformer_h_warn1;        // 重整器超温1级告警开出

    Reformer_H_Warm1_Str.Event  = ETP_REFORMER_H_WARN1;

    Fault_Status.reformer_h_warn1 = Fault_Comm_Check(&Reformer_H_Warm1_Str);
}

// 重整器超温2级故障
struct Fault_Str Reformer_H_Fault2_Str;
void Reformer_H_Fault2(void)
{
    Reformer_H_Fault2_Str.Temp   = Sample_Vals.Burn_Temp;
    Reformer_H_Fault2_Str.Func   = Fault_Cfg.func_reformer_h_fault2;        // 重整器超温2级故障投退
    Reformer_H_Fault2_Str.Set    = Fault_Cfg.set_reformer_h_fault2     < Reformer_H_Fault2_Str.Temp;// 重整器超温2级故障 触发判断结果
    Reformer_H_Fault2_Str.Reset  = Fault_Cfg.set_reformer_h_fault2*0.9 > Reformer_H_Fault2_Str.Temp;// 重整器超温2级故障 触发返回结果
    Reformer_H_Fault2_Str.Time   = Fault_Cfg.time_reformer_h_fault2*1000;   // 重整器超温2级故障时间定值，30s
    Reformer_H_Fault2_Str.Status = Fault_Status.reformer_h_fault2;          // 重整器超温2级故障状态
    Reformer_H_Fault2_Str.KO     = Fault_Cfg.ko_reformer_h_fault2;          // 重整器超温2级故障开出

    Reformer_H_Fault2_Str.Event  = ETP_REFORMER_H_FAULT2;                   // 重整器超温2级故障事件记录

    Fault_Status.reformer_h_fault2 = Fault_Comm_Check(&Reformer_H_Fault2_Str);
}


// 重整器低温1级告警
struct Fault_Str Reformer_L_Warm1_Str;
void Reformer_L_Warm1(void)
{
    Reformer_L_Warm1_Str.Temp   = Sample_Vals.Burn_Temp;
    Reformer_L_Warm1_Str.Func   = Fault_Cfg.func_reformer_l_warn1;      // 重整器低温1级告警投退
    Reformer_L_Warm1_Str.Set    = Fault_Cfg.set_reformer_l_warn1     > Reformer_L_Warm1_Str.Temp;// 重整器低温1级告警 触发判断结果
    Reformer_L_Warm1_Str.Reset  = Fault_Cfg.set_reformer_l_warn1*1.1 < Reformer_L_Warm1_Str.Temp;// 重整器低温1级告警 触发返回结果
    Reformer_L_Warm1_Str.Time   = Fault_Cfg.time_reformer_l_warn1*1000; // 重整器低温1级告警时间定值，30s
    Reformer_L_Warm1_Str.Status = Fault_Status.reformer_l_warn1;        // 重整器低温1级告警状态
    Reformer_L_Warm1_Str.KO     = Fault_Cfg.ko_reformer_l_warn1;        // 重整器低温1级告警开出

    Reformer_L_Warm1_Str.Event  = ETP_REFORMER_L_WARN1;                 // 重整器低温1级告警事件记录

    Fault_Status.reformer_l_warn1 = Fault_Comm_Check(&Reformer_L_Warm1_Str);
}

// 重整器低温2级故障
struct Fault_Str Reformer_L_Fault2_Str;
void Reformer_L_Fault2(void)
{
    Reformer_L_Fault2_Str.Temp   = Sample_Vals.Burn_Temp;
    Reformer_L_Fault2_Str.Func   = Fault_Cfg.func_reformer_l_fault2;        // 重整器低温2级故障投退
    Reformer_L_Fault2_Str.Set    = Fault_Cfg.set_reformer_l_fault2     > Reformer_L_Fault2_Str.Temp;// 重整器低温2级故障 触发判断结果
    Reformer_L_Fault2_Str.Reset  = Fault_Cfg.set_reformer_l_fault2*1.1 < Reformer_L_Fault2_Str.Temp;// 重整器低温2级故障 触发返回结果
    Reformer_L_Fault2_Str.Time   = Fault_Cfg.time_reformer_l_fault2*1000;   // 重整器低温2级故障时间定值，30s
    Reformer_L_Fault2_Str.Status = Fault_Status.reformer_l_fault2;          // 重整器低温2级故障状态
    Reformer_L_Fault2_Str.KO     = Fault_Cfg.ko_reformer_l_fault2;          // 重整器低温2级故障开出

    Reformer_L_Fault2_Str.Event  = ETP_REFORMER_L_FAULT2;                   // 重整器低温2级故障事件记录

    Fault_Status.reformer_l_fault2 = Fault_Comm_Check(&Reformer_L_Fault2_Str);
}

// 内置水箱液位低1级告警
struct Fault_Str Int_Tank_L_Warm1_Str;
void Int_Tank_L_Warm1(void)
{
    Int_Tank_L_Warm1_Str.Temp   = Sample_Vals.Int_tank_H;
    Int_Tank_L_Warm1_Str.Func   = Fault_Cfg.func_int_tank_l_warn1;      // 内置水箱液位低1级告警投退
    Int_Tank_L_Warm1_Str.Set    = Fault_Cfg.set_int_tank_l_warn1     > Int_Tank_L_Warm1_Str.Temp;// 内置水箱液位低1级告警 触发判断结果
    Int_Tank_L_Warm1_Str.Reset  = Fault_Cfg.set_int_tank_l_warn1*1.1 < Int_Tank_L_Warm1_Str.Temp;// 内置水箱液位低1级告警 触发返回结果
    Int_Tank_L_Warm1_Str.Time   = Fault_Cfg.time_int_tank_l_warn1*1000; // 内置水箱液位低1级告警时间定值，30s
    Int_Tank_L_Warm1_Str.Status = Fault_Status.int_tank_l_warn1;        // 内置水箱液位低1级告警状态
    Int_Tank_L_Warm1_Str.KO     = Fault_Cfg.ko_int_tank_l_warn1;        // 内置水箱液位低1级告警开出

    Int_Tank_L_Warm1_Str.Event  = ETP_INT_TANK_L_WARN1;                 // 内置水箱液位低1级告警事件记录

    Fault_Status.int_tank_l_warn1 = Fault_Comm_Check(&Int_Tank_L_Warm1_Str);
}

// 内置水箱液位低2级故障
struct Fault_Str Int_Tank_L_Fault2_Str;
void Int_Tank_L_Fault2(void)
{
    Int_Tank_L_Fault2_Str.Temp   = Sample_Vals.Int_tank_H;
    Int_Tank_L_Fault2_Str.Func   = Fault_Cfg.func_int_tank_l_fault2;        // 内置水箱液位低2级故障投退
    Int_Tank_L_Fault2_Str.Set    = Fault_Cfg.set_int_tank_l_fault2     > Int_Tank_L_Fault2_Str.Temp;// 内置水箱液位低2级故障 触发判断结果
    Int_Tank_L_Fault2_Str.Reset  = Fault_Cfg.set_int_tank_l_fault2*1.1 < Int_Tank_L_Fault2_Str.Temp;// 内置水箱液位低2级故障 触发返回结果
    Int_Tank_L_Fault2_Str.Time   = Fault_Cfg.time_int_tank_l_fault2*1000;   // 内置水箱液位低2级故障时间定值，30s
    Int_Tank_L_Fault2_Str.Status = Fault_Status.int_tank_l_fault2;          // 内置水箱液位低2级故障状态
    Int_Tank_L_Fault2_Str.KO     = Fault_Cfg.ko_int_tank_l_fault2;          // 内置水箱液位低2级故障开出

    Int_Tank_L_Fault2_Str.Event  = ETP_INT_TANK_L_FAULT2;                   // 内置水箱液位低2级故障事件记录

    Fault_Status.int_tank_l_fault2 = Fault_Comm_Check(&Int_Tank_L_Fault2_Str);
}

// 液压高1级告警
struct Fault_Str Pump_Pressure_Warn1_Str;
void Pump_Pressure_Warn1(void)
{
    Pump_Pressure_Warn1_Str.Temp   = Sample_Vals.Pump_Pressure;
    Pump_Pressure_Warn1_Str.Func   = Fault_Cfg.func_pump_pressure_warn1;        // 液压高1级告警投退
    Pump_Pressure_Warn1_Str.Set    = Fault_Cfg.set_pump_pressure_warn1     < Pump_Pressure_Warn1_Str.Temp;// 液压高1级告警 触发判断结果
    Pump_Pressure_Warn1_Str.Reset  = Fault_Cfg.set_pump_pressure_warn1*0.9 > Pump_Pressure_Warn1_Str.Temp;// 液压高1级告警 触发返回结果
    Pump_Pressure_Warn1_Str.Time   = Fault_Cfg.time_pump_pressure_warn1*1000;   // 液压高1级告警时间定值，30s
    Pump_Pressure_Warn1_Str.Status = Fault_Status.pump_pressure_warn1;          // 液压高1级告警状态
    Pump_Pressure_Warn1_Str.KO     = Fault_Cfg.ko_pump_pressure_warn1;          // 液压高1级告警开出

    Pump_Pressure_Warn1_Str.Event  = ETP_PUMP_PRESSURE_WARN1;                   // 液压高1级告警事件记录

    Fault_Status.pump_pressure_warn1 = Fault_Comm_Check(&Pump_Pressure_Warn1_Str);

}

// 液压高2级故障
struct Fault_Str Pump_Pressure_Fault2_Str;
void Pump_Pressure_Fault2(void)
{
    Pump_Pressure_Fault2_Str.Temp   = Sample_Vals.Pump_Pressure;
    Pump_Pressure_Fault2_Str.Func   = Fault_Cfg.func_pump_pressure_fault2;      // 液压高2级故障投退
    Pump_Pressure_Fault2_Str.Set    = Fault_Cfg.set_pump_pressure_fault2     < Pump_Pressure_Fault2_Str.Temp;// 液压高2级故障 触发判断结果
    Pump_Pressure_Fault2_Str.Reset  = Fault_Cfg.set_pump_pressure_fault2*0.9 > Pump_Pressure_Fault2_Str.Temp;// 液压高2级故障 触发返回结果
    Pump_Pressure_Fault2_Str.Time   = Fault_Cfg.time_pump_pressure_fault2*1000; // 液压高2级故障时间定值，30s
    Pump_Pressure_Fault2_Str.Status = Fault_Status.pump_pressure_fault2;        // 液压高2级故障状态
    Pump_Pressure_Fault2_Str.KO     = Fault_Cfg.ko_pump_pressure_fault2;        // 液压高2级故障开出

    Pump_Pressure_Fault2_Str.Event  = ETP_PUMP_PRESSURE_FAULT2;                 // 液压高2级故障事件记录

    Fault_Status.pump_pressure_fault2 = Fault_Comm_Check(&Pump_Pressure_Fault2_Str);
}

// 氢气气压高1级告警
struct Fault_Str Hydrogen_Pressure_H_Warn1_Str;
void Hydrogen_Pressure_H_Warn1(void)
{
    Hydrogen_Pressure_H_Warn1_Str.Temp   = Sample_Vals.Air_Pressure;
    Hydrogen_Pressure_H_Warn1_Str.Func   = Fault_Cfg.func_hydrogen_pressure_h_warn1;        // 氢气气压高1级告警投退
    Hydrogen_Pressure_H_Warn1_Str.Set    = Fault_Cfg.set_hydrogen_pressure_h_warn1     < Hydrogen_Pressure_H_Warn1_Str.Temp;// 氢气气压高1级告警 触发判断结果
    Hydrogen_Pressure_H_Warn1_Str.Reset  = Fault_Cfg.set_hydrogen_pressure_h_warn1*0.9 > Hydrogen_Pressure_H_Warn1_Str.Temp;// 氢气气压高1级告警 触发返回结果
    Hydrogen_Pressure_H_Warn1_Str.Time   = Fault_Cfg.time_hydrogen_pressure_h_warn1*1000;   // 氢气气压高1级告警时间定值，30s
    Hydrogen_Pressure_H_Warn1_Str.Status = Fault_Status.hydrogen_pressure_h_warn1;          // 氢气气压高1级告警状态
    Hydrogen_Pressure_H_Warn1_Str.KO     = Fault_Cfg.ko_hydrogen_pressure_h_warn1;          // 氢气气压高1级告警开出

    Hydrogen_Pressure_H_Warn1_Str.Event  = ETP_HYDROGEN_PRESSURE_H_WARN1;                   // 氢气气压高1级告警事件记录

    Fault_Status.hydrogen_pressure_h_warn1 = Fault_Comm_Check(&Hydrogen_Pressure_H_Warn1_Str);
}

// 氢气气压高2级故障
struct Fault_Str Hydrogen_Pressure_H_Fault2_Str;
void Hydrogen_Pressure_H_Fault2(void)
{
    Hydrogen_Pressure_H_Fault2_Str.Temp   = Sample_Vals.Air_Pressure;
    Hydrogen_Pressure_H_Fault2_Str.Func   = Fault_Cfg.func_hydrogen_pressure_h_fault2;      // 氢气气压高2级故障投退
    Hydrogen_Pressure_H_Fault2_Str.Set    = Fault_Cfg.set_hydrogen_pressure_h_fault2     < Hydrogen_Pressure_H_Fault2_Str.Temp;// 氢气气压高2级故障 触发判断结果
    Hydrogen_Pressure_H_Fault2_Str.Reset  = Fault_Cfg.set_hydrogen_pressure_h_fault2*0.9 > Hydrogen_Pressure_H_Fault2_Str.Temp;// 氢气气压高2级故障 触发返回结果
    Hydrogen_Pressure_H_Fault2_Str.Time   = Fault_Cfg.time_hydrogen_pressure_h_fault2*1000; // 氢气气压高2级故障时间定值，30s
    Hydrogen_Pressure_H_Fault2_Str.Status = Fault_Status.hydrogen_pressure_h_fault2;        // 氢气气压高2级故障状态
    Hydrogen_Pressure_H_Fault2_Str.KO     = Fault_Cfg.ko_hydrogen_pressure_h_fault2;        // 氢气气压高2级故障开出

    Hydrogen_Pressure_H_Fault2_Str.Event  = ETP_HYDROGEN_PRESSURE_H_FAULT2;                 // 氢气气压高2级故障事件记录

    Fault_Status.hydrogen_pressure_h_fault2 = Fault_Comm_Check(&Hydrogen_Pressure_H_Fault2_Str);
}

// 氢气气压低1级告警
struct Fault_Str Hydrogen_Pressure_L_Warn1_Str;
void Hydrogen_Pressure_L_Warn1(void)
{
    Hydrogen_Pressure_L_Warn1_Str.Temp   = Sample_Vals.Air_Pressure;
    Hydrogen_Pressure_L_Warn1_Str.Func   = Fault_Cfg.func_hydrogen_pressure_l_warn1;        // 氢气气压低1级告警投退
    Hydrogen_Pressure_L_Warn1_Str.Set    = Fault_Cfg.set_hydrogen_pressure_l_warn1     > Hydrogen_Pressure_L_Warn1_Str.Temp;// 氢气气压低1级告警 触发判断结果
    Hydrogen_Pressure_L_Warn1_Str.Reset  = Fault_Cfg.set_hydrogen_pressure_l_warn1*1.1 < Hydrogen_Pressure_L_Warn1_Str.Temp;// 氢气气压低1级告警 触发返回结果
    Hydrogen_Pressure_L_Warn1_Str.Time   = Fault_Cfg.time_hydrogen_pressure_l_warn1*1000;   // 氢气气压低1级告警时间定值，30s
    Hydrogen_Pressure_L_Warn1_Str.Status = Fault_Status.hydrogen_pressure_l_warn1;          // 氢气气压低1级告警状态
    Hydrogen_Pressure_L_Warn1_Str.KO     = Fault_Cfg.ko_hydrogen_pressure_l_warn1;          // 氢气气压低1级告警开出

    Hydrogen_Pressure_L_Warn1_Str.Event  = ETP_HYDROGEN_PRESSURE_L_WARN1;                   // 氢气气压低1级告警事件记录

    Fault_Status.hydrogen_pressure_l_warn1 = Fault_Comm_Check(&Hydrogen_Pressure_L_Warn1_Str);
}

// 氢气气压低2级故障
struct Fault_Str Hydrogen_Pressure_L_Fault2_Str;
void Hydrogen_Pressure_L_Fault2(void)
{
    Hydrogen_Pressure_L_Fault2_Str.Temp   = Sample_Vals.Air_Pressure;
    Hydrogen_Pressure_L_Fault2_Str.Func   = Fault_Cfg.func_hydrogen_pressure_l_fault2;        // 氢气气压低2级故障投退
    Hydrogen_Pressure_L_Fault2_Str.Set    = Fault_Cfg.set_hydrogen_pressure_l_fault2     > Hydrogen_Pressure_L_Fault2_Str.Temp;// 氢气气压低2级故障 触发判断结果
    Hydrogen_Pressure_L_Fault2_Str.Reset  = Fault_Cfg.set_hydrogen_pressure_l_fault2*1.1 < Hydrogen_Pressure_L_Fault2_Str.Temp;// 氢气气压低2级故障 触发返回结果
    Hydrogen_Pressure_L_Fault2_Str.Time   = Fault_Cfg.time_hydrogen_pressure_l_fault2*1000;   // 氢气气压低2级故障时间定值，30s
    Hydrogen_Pressure_L_Fault2_Str.Status = Fault_Status.hydrogen_pressure_l_fault2;          // 氢气气压低2级故障状态
    Hydrogen_Pressure_L_Fault2_Str.KO     = Fault_Cfg.ko_hydrogen_pressure_l_fault2;          // 氢气气压低2级故障开出

    Hydrogen_Pressure_L_Fault2_Str.Event  = ETP_HYDROGEN_PRESSURE_L_FAULT2;                    // 氢气气压低2级故障事件记录

    Fault_Status.hydrogen_pressure_l_fault2 = Fault_Comm_Check(&Hydrogen_Pressure_L_Fault2_Str);
}

// 电堆电压高1级告警
struct Fault_Str Elec_U_H_Warn1_Str;
void Elec_U_H_Warn1(void)
{
    Elec_U_H_Warn1_Str.Temp   = Sample_Vals.Elec_U;
    Elec_U_H_Warn1_Str.Func   = Fault_Cfg.func_elec_u_h_warn1;        // 电堆电压高1级告警投退
    Elec_U_H_Warn1_Str.Set    = Fault_Cfg.set_elec_u_h_warn1     < Elec_U_H_Warn1_Str.Temp;// 电堆电压高1级告警 触发判断结果
    Elec_U_H_Warn1_Str.Reset  = Fault_Cfg.set_elec_u_h_warn1*0.9 > Elec_U_H_Warn1_Str.Temp;// 电堆电压高1级告警 触发返回结果
    Elec_U_H_Warn1_Str.Time   = Fault_Cfg.time_elec_u_h_warn1*1000;   // 电堆电压高1级告警时间定值，30s
    Elec_U_H_Warn1_Str.Status = Fault_Status.Elec_u_h_warn1;          // 电堆电压高1级告警状态
    Elec_U_H_Warn1_Str.KO     = Fault_Cfg.ko_elec_u_h_warn1;          // 电堆电压高1级告警开出

    Elec_U_H_Warn1_Str.Event  = ETP_ELEC_U_H_WARN1;                    // 电堆电压高1级告警记录

    Fault_Status.Elec_u_h_warn1 = Fault_Comm_Check(&Elec_U_H_Warn1_Str);
}

// 电堆电压高2级故障
struct Fault_Str Elec_U_H_Fault2_Str;
void Elec_U_H_Fault2(void)
{
    Elec_U_H_Fault2_Str.Temp   = Sample_Vals.Elec_U;
    Elec_U_H_Fault2_Str.Func   = Fault_Cfg.func_elec_u_h_fault2;        // 电堆电压高2级故障投退
    Elec_U_H_Fault2_Str.Set    = Fault_Cfg.set_elec_u_h_fault2     < Elec_U_H_Fault2_Str.Temp;// 电堆电压高2级故障 触发判断结果
    Elec_U_H_Fault2_Str.Reset  = Fault_Cfg.set_elec_u_h_fault2*0.9 > Elec_U_H_Fault2_Str.Temp;// 电堆电压高2级故障 触发返回结果
    Elec_U_H_Fault2_Str.Time   = Fault_Cfg.time_elec_u_h_fault2*1000;   // 电堆电压高2级故障时间定值，30s
    Elec_U_H_Fault2_Str.Status = Fault_Status.Elec_u_h_fault2;          // 电堆电压高2级故障状态
    Elec_U_H_Fault2_Str.KO     = Fault_Cfg.ko_elec_u_h_fault2;          // 电堆电压高2级故障开出

    Elec_U_H_Fault2_Str.Event  = ETP_ELEC_U_H_FAULT2;                    // 电堆电压高2级故障事件记录

    Fault_Status.Elec_u_h_fault2 = Fault_Comm_Check(&Elec_U_H_Fault2_Str);
}

// 电堆电压低1级告警
struct Fault_Str Elec_U_L_Warn1_Str;
void Elec_U_L_Warn1(void)
{
    Elec_U_L_Warn1_Str.Temp   = Sample_Vals.Elec_U;
    Elec_U_L_Warn1_Str.Func   = Fault_Cfg.func_elec_u_l_warn1;        // 电堆电压低1级告警投退
    Elec_U_L_Warn1_Str.Set    = Fault_Cfg.set_elec_u_l_warn1     > Elec_U_L_Warn1_Str.Temp;// 电堆电压低1级告警 触发判断结果
    Elec_U_L_Warn1_Str.Reset  = Fault_Cfg.set_elec_u_l_warn1*1.1 < Elec_U_L_Warn1_Str.Temp;// 电堆电压低1级告警 触发返回结果
    Elec_U_L_Warn1_Str.Time   = Fault_Cfg.time_elec_u_l_warn1*1000;   // 电堆电压低1级告警时间定值，30s
    Elec_U_L_Warn1_Str.Status = Fault_Status.Elec_u_l_warn1;          // 电堆电压低1级告警状态
    Elec_U_L_Warn1_Str.KO     = Fault_Cfg.ko_elec_u_l_warn1;          // 电堆电压低1级告警开出

    Elec_U_L_Warn1_Str.Event  = ETP_ELEC_U_L_WARN1;                    // 电堆电压低1级告警事件记录

    Fault_Status.Elec_u_l_warn1 = Fault_Comm_Check(&Elec_U_L_Warn1_Str);
}

// 电堆电压低2级故障
struct Fault_Str Elec_U_L_Fault2_Str;
void Elec_U_L_Fault2(void)
{
    Elec_U_L_Fault2_Str.Temp   = Sample_Vals.Elec_U;
    Elec_U_L_Fault2_Str.Func   = Fault_Cfg.func_elec_u_l_fault2;        // 电堆电压低2级故障投退
    Elec_U_L_Fault2_Str.Set    = Fault_Cfg.set_elec_u_l_fault2     > Elec_U_L_Fault2_Str.Temp;// 电堆电压低2级故障 触发判断结果
    Elec_U_L_Fault2_Str.Reset  = Fault_Cfg.set_elec_u_l_fault2*1.1 < Elec_U_L_Fault2_Str.Temp;// 电堆电压低2级故障 触发返回结果
    Elec_U_L_Fault2_Str.Time   = Fault_Cfg.time_elec_u_l_fault2*1000;   // 电堆电压低2级故障时间定值，30s
    Elec_U_L_Fault2_Str.Status = Fault_Status.Elec_u_l_fault2;          // 电堆电压低2级故障状态
    Elec_U_L_Fault2_Str.KO     = Fault_Cfg.ko_elec_u_l_fault2;          // 电堆电压低2级故障开出

    Elec_U_L_Fault2_Str.Event  = ETP_ELEC_U_L_FAULT2;                    // 电堆电压低2级故障事件记录

    Fault_Status.Elec_u_l_fault2 = Fault_Comm_Check(&Elec_U_L_Fault2_Str);
}

// 电堆超温1级告警
struct Fault_Str Elec_Tmep_H_Warn1_Str;
void Elec_Tmep_H_Warn1(void)
{
    Elec_Tmep_H_Warn1_Str.Temp   = Sample_Vals.Elec_Temp;
    Elec_Tmep_H_Warn1_Str.Func   = Fault_Cfg.func_elec_temp1_h_warn1;        // 电堆超温1级告警投退
    Elec_Tmep_H_Warn1_Str.Set    = Fault_Cfg.set_elec_temp1_h_warn1     < Elec_Tmep_H_Warn1_Str.Temp;// 电堆超温1级告警 触发判断结果
    Elec_Tmep_H_Warn1_Str.Reset  = Fault_Cfg.set_elec_temp1_h_warn1*0.9 > Elec_Tmep_H_Warn1_Str.Temp;// 电堆超温1级告警 触发返回结果
    Elec_Tmep_H_Warn1_Str.Time   = Fault_Cfg.time_elec_temp1_h_warn1*1000;   // 电堆超温1级告警时间定值，30s
    Elec_Tmep_H_Warn1_Str.Status = Fault_Status.Elec_temp1_h_warn1;          // 电堆超温1级告警状态
    Elec_Tmep_H_Warn1_Str.KO     = Fault_Cfg.ko_elec_temp1_h_warn1;          // 电堆超温1级告警开出

    Elec_Tmep_H_Warn1_Str.Event  = ETP_ELEC_TEMP1_H_WARN1;                    // 电堆超温1级告警事件记录

    Fault_Status.Elec_temp1_h_warn1 = Fault_Comm_Check(&Elec_Tmep_H_Warn1_Str);
}

// 电堆超温2级故障
struct Fault_Str Elec_Tmep_H_Fault2_Str;
void Elec_Tmep_H_Fault2(void)
{
    Elec_Tmep_H_Fault2_Str.Temp   = Sample_Vals.Elec_Temp;
    Elec_Tmep_H_Fault2_Str.Func   = Fault_Cfg.func_elec_temp1_h_fault2;        // 电堆超温2级故障投退
    Elec_Tmep_H_Fault2_Str.Set    = Fault_Cfg.set_elec_temp1_h_fault2     < Elec_Tmep_H_Fault2_Str.Temp;// 电堆超温2级故障 触发判断结果
    Elec_Tmep_H_Fault2_Str.Reset  = Fault_Cfg.set_elec_temp1_h_fault2*0.9 > Elec_Tmep_H_Fault2_Str.Temp;// 电堆超温2级故障 触发返回结果
    Elec_Tmep_H_Fault2_Str.Time   = Fault_Cfg.time_elec_temp1_h_fault2*1000;   // 电堆超温2级故障时间定值，30s
    Elec_Tmep_H_Fault2_Str.Status = Fault_Status.Elec_temp1_h_fault2;          // 电堆超温2级故障状态
    Elec_Tmep_H_Fault2_Str.KO     = Fault_Cfg.ko_elec_temp1_h_fault2;          // 电堆超温2级故障开出

    Elec_Tmep_H_Fault2_Str.Event  = ETP_ELEC_TEMP1_H_FAULT2;                    // 电堆超温2级故障事件记录

    Fault_Status.Elec_temp1_h_fault2 = Fault_Comm_Check(&Elec_Tmep_H_Fault2_Str);
}



// 空闲时告警和故障判断
uint32_t Engine_Idle_Cnt = 0;
void Engine_Idle_Fault_Logic(void)
{
    //10ms
    Pump_Pressure_Warn1();          // 液压高1级告警
    Pump_Pressure_Fault2();         // 液压高2级故障
    Hydrogen_Pressure_H_Warn1();    // 氢气气压高1级告警
    Hydrogen_Pressure_H_Fault2();   // 氢气气压高2级故障

    // 100ms
    if(0 == Engine_Idle_Cnt%10)
    {
        Elec_U_H_Warn1();           // 电堆电压高1级告警
        Elec_U_H_Fault2();          // 电堆电压高2级故障
        Elec_Tmep_H_Warn1();        // 电堆超温1级告警
        Elec_Tmep_H_Fault2();       // 电堆超温2级故障
    }
    // 1s
    if(0 == Engine_Idle_Cnt%100)
    {
        Reformer_H_Warm1();     // 重整器超温1级告警
        Reformer_H_Fault2();    // 重整器超温2级故障
        Int_Tank_L_Warm1();     // 内置水箱液位低1级告警
        Int_Tank_L_Fault2();    // 内置水箱液位低2级故障
    }
    // 10s
    if(0 == Engine_Idle_Cnt%1000)
    {

    }
    Engine_Idle_Cnt++;

    // 重整器超温
}
// 启动时告警和故障判断
uint32_t Engine_Start_Cnt = 0;
void Engine_Start_Fault_Logic(void)
{
    //10ms
    Pump_Pressure_Warn1();          // 液压高1级告警
    Pump_Pressure_Fault2();         // 液压高2级故障

    // 100ms
    if(0 == Engine_Start_Cnt%10)
    {

    }
    // 1s
    if(0 == Engine_Start_Cnt%100)
    {
        Int_Tank_L_Warm1();     // 内置水箱液位低1级告警
        Int_Tank_L_Fault2();    // 内置水箱液位低2级故障
    }
    // 10s
    if(0 == Engine_Start_Cnt%1000)
    {

    }
    Engine_Start_Cnt++;
    rt_thread_mdelay(10);

    // 重整器超温
}

// 运行时告警和故障判断
uint32_t Engine_Running_Cnt = 0;
void Engine_Running_Fault_Logic(void)
{
    //10ms
    Pump_Pressure_Warn1();          // 液压高1级告警
    Pump_Pressure_Fault2();         // 液压高2级故障
    Hydrogen_Pressure_H_Warn1();    // 氢气气压高1级告警
    Hydrogen_Pressure_H_Fault2();   // 氢气气压高2级故障
    Hydrogen_Pressure_L_Warn1();    // 氢气气压低1级告警
    Hydrogen_Pressure_L_Fault2();   // 氢气气压低2级故障

    // 100ms
    if(0 == Engine_Running_Cnt%10)
    {
        Elec_U_H_Warn1();           // 电堆电压高1级告警
        Elec_U_H_Fault2();          // 电堆电压高2级故障
        Elec_U_L_Warn1();           // 电堆电压低1级告警
        Elec_U_L_Fault2();          // 电堆电压低2级故障
        Elec_Tmep_H_Warn1();        // 电堆超温1级告警
        Elec_Tmep_H_Fault2();       // 电堆超温2级故障
    }
    // 1s
    if(0 == Engine_Running_Cnt%100)
    {
        Reformer_H_Warm1();     // 重整器超温1级告警
        Reformer_H_Fault2();    // 重整器超温2级故障
        Reformer_L_Warm1();     // 重整器低温1级告警
        Reformer_L_Fault2();    // 重整器低温2级故障
        Int_Tank_L_Warm1();     // 内置水箱液位低1级告警
        Int_Tank_L_Fault2();    // 内置水箱液位低2级故障
    }
    // 10s
    if(0 == Engine_Running_Cnt%1000)
    {

    }
    Engine_Running_Cnt++;
    rt_thread_mdelay(10);
}

void Fault_Logic_thread_entry(void* p)
{
    while(1)
    {
        switch (engine_sta)
        {
            case ENGINE_STA_IDLE:
                Engine_Idle_Fault_Logic();
                break;
            case ENGINE_STA_START:
                Engine_Start_Fault_Logic();
                break;
            case ENGINE_STA_RUNNING:
                Engine_Running_Fault_Logic();
                break;
            case ENGINE_STA_CLOSING:

                break;
            default:
                break;
        }
        rt_thread_mdelay(10);
    }
}

