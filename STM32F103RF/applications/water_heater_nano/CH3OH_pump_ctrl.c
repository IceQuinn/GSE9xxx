/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-09-06     IP155       the first version
 */
#include "CH3OH_pump_ctrl.h"
#include "Pump_Ctrl.h"
#include "user_ex_flash_mgmt.h"
#include "user_flash.h"
#include "event_deal.h"
#include "AB_check.h"
#include "user_iwdg.h"

#include <time.h>

#define DBG_TAG "CH3OH_cfg"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>

#define func_ctu_read       flash_read
#define func_ctu_write      flash_write

struct CH3OH_Cfg_Str CH3OH_cfg;

// 热水器甲醇泵控制

void CH3OH_Pump_Pwr_Ctrl(uint8_t new_ctrl)
{
    PUMP_PWR_Ctrl(new_ctrl);
}

/* 获取热水器甲醇泵电源状态 */
uint8_t Get_CH3OH_Pump_Pwr(void)
{
    return Get_Pump_Pwr();
}

uint16_t CH3OH_Rate = 0;
uint32_t CH3OH_Start_Time = 0;  // 甲醇泵启动时间
void CH3OH_Pump_Speed_Ctrl(uint16_t rate)
{
    if(rate)
    {
        time_t now;
        now = time(RT_NULL);
        CH3OH_Start_Time = now;
    }
    else
    {
        CH3OH_Start_Time = 0;
    }
    CH3OH_Rate = rate;
    PUMP_Speed_Ctrl(rate);
}

// 获取控制数值
uint16_t Get_CH3OH_Pump_Ctrl_Val(void)
{
    return Get_Pump_Ctrl_Val();
}
void CH3OH_Show_CH3OH(void)
{
    rt_kprintf("[%d]CH3OH_cfg.CH3OH_Used_Min = %d\n", rt_tick_get()/1000, CH3OH_cfg.CH3OH_Used_Min);
    rt_kprintf("[%d]CH3OH_cfg.CH3OH_Used = %d\n", rt_tick_get()/1000, CH3OH_cfg.CH3OH_Used);
    rt_kprintf("[%d]CH3OH_cfg.CH3OH_Used_Time = %d\n", rt_tick_get()/1000, CH3OH_cfg.CH3OH_Used_Time);
    rt_kprintf("[%d]CH3OH_cfg.Start_Pump_Rate = %d\n", rt_tick_get()/1000, CH3OH_cfg.Start_Pump_Rate);
    rt_kprintf("[%d]CH3OH_cfg.Start_Pemp_Wait = %d\n", rt_tick_get()/1000, CH3OH_cfg.Start_Pemp_Wait);
}


void CH3OH_Para_Reset(void)
{
    CH3OH_cfg.CH3OH_Used_Min = 18;      // 每分钟甲醇使用量，单位g
    CH3OH_cfg.CH3OH_Used = 0;           // 甲醇总使用量，单位g
    CH3OH_cfg.CH3OH_Used_Time = 0;      // 甲醇泵使用时间
    CH3OH_cfg.Start_Pump_Rate = 300;    // 启动时甲醇泵泵控
    CH3OH_cfg.Start_Pemp_Wait = 3*1000; // 打开甲醇泵后等多久开启水泵

    LOG_D("reset CH3OH cfg success\n");
}

void CH3OH_Para_save(void)
{
    AB_save(func_ctu_write, CH3OH_USED_ADDR_A, CH3OH_USED_ADDR_B, &CH3OH_cfg, CH3OH_CFG_VER, sizeof(CH3OH_cfg), "FLASH:CH3OH CFG ");
}
MSH_CMD_EXPORT(CH3OH_Para_save, CH3OH_Para_save);

//恢复默认值并保存
void CH3OH_Para_set_default(void)
{
    CH3OH_Para_Reset();
    CH3OH_Para_save();
    CH3OH_Show_CH3OH();
    post_cache_event(ETP_CH3OH_PARA_CHECK_ERROR, SET, RT_NULL);
}
MSH_CMD_EXPORT(CH3OH_Para_set_default, CH3OH_Para_set_default);


/* 获取水泵反馈速度 */
uint8_t Get_CH3OH_Pump_Feedback(void)
{
    return Get_Pump_Feedback();
}



void CH3OH_Para_Init(void)
{
    int check_sta = 0;
    check_sta = AB_check(func_ctu_read,     //读接口
                func_ctu_write,             //写接口
                CH3OH_USED_ADDR_A,              //A区地址
                CH3OH_USED_ADDR_B,              //B区地址
                &CH3OH_cfg,                   //数据内存
                sizeof(CH3OH_cfg),            //数据大小
                "FLASH:CH3OH CFG ");         //描述

    if(0 == check_sta)
    {
        //执行参数升级功能
        if(sizeof(CH3OH_cfg) - sizeof(rcd_header) != CH3OH_cfg.hdr.len)
        {
            rt_memset(&CH3OH_cfg, 0, sizeof(CH3OH_cfg));
            CH3OH_Para_set_default();
        }
        else
        {
            CH3OH_Show_CH3OH();
        }
    }
    else
    {
        post_cache_event(ETP_CH3OH_PARA_CHECK_ERROR, SET, RT_NULL);
        rt_memset(&CH3OH_cfg, 0, sizeof(CH3OH_cfg));
        CH3OH_Para_set_default();
    }
}


#define CH3OH_USED_CALC_TIMEOUT 60      // 多长时间计算一次
#define CH3OH_USED_SAVE_TIMEOUT 5       // 计算多少次保存一次
void CH3OH_Used_Thread(void *Para)
{
    uint8_t Calc_Cnt = 0;
    CH3OH_Para_Init();
    while(1)
    {
        if(0 != CH3OH_Start_Time)
        {
            time_t now;
            now = time(RT_NULL);
            if((now - CH3OH_Start_Time) > CH3OH_USED_CALC_TIMEOUT)
            {
                CH3OH_cfg.CH3OH_Used += CH3OH_cfg.CH3OH_Used_Min;
                CH3OH_cfg.CH3OH_Used_Time += 60;
                CH3OH_Start_Time = now;
                Calc_Cnt++;
            }

            // 每计算N次保存一次
            if((0 == (Calc_Cnt%CH3OH_USED_SAVE_TIMEOUT)) && (Calc_Cnt > 0))
            {
                CH3OH_Para_save();
                CH3OH_Show_CH3OH();
                Calc_Cnt = 0;
            }
        }
        else
        {
            // 停止后，如果还没有保存的进行保存
            if(0 != Calc_Cnt)
            {
                CH3OH_Para_save();
                CH3OH_Show_CH3OH();
                Calc_Cnt = 0;
            }
        }
        iwdg_entry();
        rt_thread_mdelay(1000);
    }
}


