/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-09-05     IP155       the first version
 */

#include "drv_common.h"

#include "water_heater_nano.h"
#include "whn_water_ctrl.h"
#include "CH3OH_pump_ctrl.h"
#include "adc_get.h"
#include "ctu_cfg.h"
#include "drv_AiP74HC.h"

struct rt_semaphore Sem_WHN = {0};
#define SEM_WHN_NAME    "whn"

uint8_t  WHN_Func_Sta = 0;      // 0：停止，1：运行

#define WHN_TEMP_UP_TIEOUT  2     // 升温保持时间
#define WHN_TEMP_UP_SET     300   //出水温大于进水N度，认为是加热
//#define WHN_TEMP_ERR_TIMEOUT    2*60


// 用于判断加热情况
uint32_t Last_WHN_Temp_Up_Tick = 0; // 热水器上次温度上升计数值
uint8_t  Last_WHN_Temp_Up_Sta = 0;   // 上次热水器加热状态：出水温度大于进水温度N度，持续X分钟，认为加热
uint8_t  WHN_Temp_Up_Sta = 0;   // 热水器加热状态：出水温度大于进水温度N度，持续X分钟，认为加热，值为1

// 用于判断加热状态复归
uint32_t Last_WHN_Temp_Down_Tick = 0; // 热水器上次温度下降计数值
uint8_t  Last_WHN_Temp_Down_Sta = 0;   //上次热水器加热状态：出水温度大于进水温度N度，持续X分钟，认为加热

#define FIRE_FAILED_TIMEOUT     30  // 判断长时间未处于加热状态
#define FIRE_FAILED_NO_CHECK    3*60// 3分钟后不进行判断
uint32_t Last_WHN_Fire_Failed_Tick = 0; // 热水器上次判点火失败计数计数值
uint8_t  Last_WHN_Fire_Failed = 0;   // 点火失败状态：0：正常，1：失败
uint8_t  WHN_Fire_Failed = 0;   // 点火失败状态：0：正常，1：失败
uint8_t  WHN_Fire_Failed_Cnt = 0;   // 点火失败次数

// 自动模式下，频繁启停失败相关参数
#define START_FAILED_CNT    3       // 允许失败三次
#define START_FAILED_DELAY  1      // 失败3次后休息10分钟
#define START_DELAY_CNT     3       // 休息3次后不在自动启动

uint32_t WHN_Fire_Failed_Tick = 0;  // 点火失败3次计数10分钟
uint8_t  WHN_Frie_Delay_Cnt = 0;    // 休息10分钟计数

uint8_t  WHN_Fire_Failed_Flg = 0;

void WHN_Fire_Failed_Flg_Rst(void)
{
    WHN_Fire_Failed_Flg = 0;
}
MSH_CMD_EXPORT(WHN_Fire_Failed_Flg_Rst, WHN_Fire_Failed_Flg_Rst);

enum{
    WHN_IDLE,       // 空闲
    WHN_STARTING,   // 启动中
    WHN_RUNNING,    // 运行中
    WHN_STOPPING,   // 停止中
};

uint8_t WHN_Ctrl_Mode_Sta = WHN_IDLE;  //运行状态机

// 手动模式下空闲处理
void WHN_Ctrl_Mode_Idle(void)
{
    if((1 == WHN_Func_Sta) && (EX_TANK_HIGH == Ex_Tank_Level_Get(EX_TANK_NO1)))
    {
        rt_kprintf("[%d]WHN STARTING...\n", rt_tick_get()/1000);
        WHN_Ctrl_Mode_Sta = WHN_STARTING;
    }
    if((1 == WHN_Func_Sta) && (EX_TANK_HIGH != Ex_Tank_Level_Get(EX_TANK_NO1)))
    {
        rt_kprintf("[%d]WHN Ex Tank LOW -> %d, Hand Ctrl Start Failed!\n", rt_tick_get()/1000, Ex_Tank_Level_Get(EX_TANK_NO1));
        WHN_Func_Sta = 0;
    }

}
// 自动模式下空闲处理
void WHN_Ctrl_Auto_Mode_Idle(void)
{
    if((Sample_Vals.Ex_Tank_Temp1 < ctu_cfg.WHN_Cold_Start_Temp)
            && (EX_TANK_HIGH == Ex_Tank_Level_Get(EX_TANK_NO1))
            && (1 != WHN_Fire_Failed_Flg))
    {
        if(START_FAILED_CNT == WHN_Fire_Failed_Cnt)
        {
            // 点火失败3次停10分钟
            if(0 == WHN_Fire_Failed_Tick)
            {
                rt_kprintf("[%d]WHN Auto START Failed Cnt = %d, Sleep Start\n", rt_tick_get()/1000, WHN_Fire_Failed_Cnt);
                WHN_Fire_Failed_Tick = rt_tick_get();
            }
            else if((rt_tick_get() - WHN_Fire_Failed_Tick) > START_FAILED_DELAY * 60 *1000)
            {
                // 10分钟后清零，再开始计数
                WHN_Fire_Failed_Tick = 0;
                WHN_Fire_Failed_Cnt = 0;
                WHN_Frie_Delay_Cnt++;
                rt_kprintf("[%d]WHN Auto START Failed, Sleep Cnt = %d\n", rt_tick_get()/1000, WHN_Frie_Delay_Cnt);
                if(START_DELAY_CNT == WHN_Frie_Delay_Cnt)
                {
                    // 休息10分钟3次以上，永久停止
                    WHN_Frie_Delay_Cnt = 0;
                    WHN_Fire_Failed_Flg = 1;
                    rt_kprintf("[%d]WHN Auto START Failed, Failed Flg = %d, Stop EverTime!!!\n", rt_tick_get()/1000, WHN_Fire_Failed_Flg);
                }
            }
        }
        else
        {
            rt_kprintf("[%d]WHN Auto STARTING...\n", rt_tick_get()/1000);
            WHN_Func_Sta = 1;
            WHN_Ctrl_Mode_Sta = WHN_STARTING;
        }

    }
}

uint8_t  Ctrl_Mode_Start_Flg = 0;   // 启动标志位
uint32_t Ctrl_Mode_Start_Tick = 0;
// 手动模式下启动中处理
void WHN_Ctrl_Mode_Starting(void)
{
    if(0 == Ctrl_Mode_Start_Flg)
    {
        CH3OH_Pump_Speed_Ctrl(CH3OH_cfg.Start_Pump_Rate);      // 开启甲醇泵
        rt_thread_mdelay(CH3OH_cfg.Start_Pemp_Wait);       // 延时等甲醇泵到热水器里去
        WHN_Water_Ctrl(1);              // 开启水泵

        Ctrl_Mode_Start_Flg = 1;
        Ctrl_Mode_Start_Tick = rt_tick_get();
    }
    else
    {
        if((rt_tick_get() - Ctrl_Mode_Start_Tick) > 30 *1000)   // 等待30s进入运行状态
        {
            Ctrl_Mode_Start_Flg = 0;
            rt_kprintf("[%d]WHN RUNNING...\n", rt_tick_get()/1000);
            WHN_Ctrl_Mode_Sta = WHN_RUNNING;
        }
    }
    // 启动过程中收到停止命令
    if(0 == WHN_Func_Sta)
    {
        Ctrl_Mode_Start_Flg = 0;
        rt_kprintf("[%d]WHN STOPPING...\n", rt_tick_get()/1000);
        WHN_Ctrl_Mode_Sta = WHN_STOPPING;
    }

    if(EX_TANK_HIGH != Ex_Tank_Level_Get(EX_TANK_NO1))
    {
        rt_kprintf("[%d]WHN Ex Tank LOW:%d!!! %d\n", rt_tick_get()/1000, Ex_Tank_Level_Get(EX_TANK_NO1));
        WHN_Ctrl_Mode_Sta = WHN_STOPPING;
    }
}
// 自动模式下启动中处理
void WHN_Ctrl_Auto_Mode_Starting(void)
{
    if(0 == Ctrl_Mode_Start_Flg)
    {
        CH3OH_Pump_Speed_Ctrl(CH3OH_cfg.Start_Pump_Rate);      // 开启甲醇泵
        rt_thread_mdelay(CH3OH_cfg.Start_Pemp_Wait);       // 延时等甲醇泵到热水器里去
        WHN_Water_Ctrl(1);              // 开启水泵

        Ctrl_Mode_Start_Flg = 1;
        Ctrl_Mode_Start_Tick = rt_tick_get();
    }
    else
    {
        if((rt_tick_get() - Ctrl_Mode_Start_Tick) > 30 *1000)   // 等待30s进入运行状态
        {
            Ctrl_Mode_Start_Flg = 0;
            rt_kprintf("[%d]WHN RUNNING...\n", rt_tick_get()/1000);
            WHN_Ctrl_Mode_Sta = WHN_RUNNING;
        }
    }
    if(EX_TANK_HIGH != Ex_Tank_Level_Get(EX_TANK_NO1))
    {
        rt_kprintf("[%d]WHN Ex Tank LOW:%d!!! %d\n", rt_tick_get()/1000, Ex_Tank_Level_Get(EX_TANK_NO1));
        WHN_Ctrl_Mode_Sta = WHN_STOPPING;
    }
}

// 热水器加热状态判断
void WHN_Temp_Up_Check(void)
{
    if((0 == WHN_Temp_Up_Sta) && ((Sample_Vals.Ex_Tank_Temp4 - Sample_Vals.Ex_Tank_Temp3) > WHN_TEMP_UP_SET))
    {
        if(0 == Last_WHN_Temp_Up_Sta)   // 降转升
        {
            Last_WHN_Temp_Up_Sta = 1;
            Last_WHN_Temp_Up_Tick = rt_tick_get();
        }
        else    // 处于升温
        {
            if((rt_tick_get() - Last_WHN_Temp_Up_Tick) > WHN_TEMP_UP_TIEOUT * 1000)   // 升温保持2s
            {
                rt_kprintf("[%d]WHN TEMP UPING...\n", rt_tick_get()/1000);
                Last_WHN_Temp_Up_Sta = 0;
                WHN_Temp_Up_Sta = 1;    // 处于加热状态
            }
        }
    }

    // 处于加热状态下判断是否降温
    if(WHN_Temp_Up_Sta)
    {
        if((Sample_Vals.Ex_Tank_Temp4 - Sample_Vals.Ex_Tank_Temp3) < WHN_TEMP_UP_SET - 100)
        {
            if(0 == Last_WHN_Temp_Up_Sta)   // 升转降
            {
                Last_WHN_Temp_Up_Sta = 1;
                Last_WHN_Temp_Down_Tick = rt_tick_get();
            }
            else    // 处于升温
            {
                if((rt_tick_get() - Last_WHN_Temp_Down_Tick) > WHN_TEMP_UP_TIEOUT * 1000)   // 升温保持2s
                {
                    Last_WHN_Temp_Up_Sta = 0;
                    rt_kprintf("[%d]WHN TEMP DOWNING...\n", rt_tick_get()/1000);
                    WHN_Temp_Up_Sta = 0;    // 处于降温状态
                    rt_kprintf("[%d]WHN STOPPING...\n", rt_tick_get()/1000);
                    WHN_Ctrl_Mode_Sta = WHN_STOPPING;
                }
            }
        }
    }
}

// 点火状态判断
void WHN_Fire_Sta_Check(void)
{
    // 点火状态判断
    if(0 == WHN_Temp_Up_Sta)
    {
        if(0 == Last_WHN_Fire_Failed)
        {
            Last_WHN_Fire_Failed = 1;
            Last_WHN_Fire_Failed_Tick  = rt_tick_get();
        }
        else
        {
            if(((rt_tick_get() - Last_WHN_Fire_Failed_Tick) > FIRE_FAILED_TIMEOUT * 1000)
                    && ((rt_tick_get() - Last_WHN_Fire_Failed_Tick) < FIRE_FAILED_NO_CHECK * 1000))   // 持续10s处于未加热状态
            {
                Last_WHN_Fire_Failed = 0;
                WHN_Fire_Failed = 1;
                if(0 == ctu_cfg.WHN_Mode)
                {
                    // 手动模式
                    rt_kprintf("[%d]WHN Fire Failed\n", rt_tick_get()/1000);
                }
                else
                {
                    WHN_Fire_Failed_Cnt++;  // 自动模式下失败次数计数

                    rt_kprintf("[%d]WHN Fire Failed, Cnt = %d\n", rt_tick_get()/1000, WHN_Fire_Failed_Cnt);
                }

                WHN_Ctrl_Mode_Sta = WHN_STOPPING;
            }
        }
    }
    else
    {
        if(1 == Last_WHN_Fire_Failed)
        {
            if(((rt_tick_get() - Last_WHN_Fire_Failed_Tick) > FIRE_FAILED_TIMEOUT * 1000)
                    && ((rt_tick_get() - Last_WHN_Fire_Failed_Tick) < FIRE_FAILED_NO_CHECK * 1000))
            {
                rt_kprintf("[%d]WHN Fire Succes\n", rt_tick_get()/1000);
                // 超过3min清除上次点火失败的标志位
                WHN_Fire_Failed = 0;
                Last_WHN_Fire_Failed = 0;

                WHN_Fire_Failed_Cnt = 0;  // 自动模式下失败次数计数清零
                WHN_Fire_Failed_Tick = 0;   // 点火成功后计数清零
                WHN_Frie_Delay_Cnt = 0;     // 点火成功后休息次数清零
            }

        }
    }
}

#define OVER_TEMP_TIMEOUT   10      // 超温保持时间 ，s
uint8_t Last_Over_Temp_Flg = 0; // 上次超温状态，0：未超温，1超温
uint32_t Last_Over_Temp_Tick = 0;// 上次超温计数值
// 手动模式下，温度超温告警
void WHN_Over_Temp_Check1(void)
{
    if(Sample_Vals.Ex_Tank_Temp1 > ctu_cfg.WHN_Cold_Stop_Temp)
    {
        if(0 == Last_Over_Temp_Flg)
        {
            Last_Over_Temp_Flg = 1;
            Last_Over_Temp_Tick = rt_tick_get();
        }
        else
        {
            if((rt_tick_get() - Last_Over_Temp_Tick) > OVER_TEMP_TIMEOUT * 1000)
            {
                rt_kprintf("[%d]WHN TEMP OVER %d\n", rt_tick_get()/1000, ctu_cfg.WHN_Cold_Stop_Temp);
//                WHN_Pwr_Ctrl(0);   // 关水泵
//                CH3OH_Pump_Speed_Ctrl(0);      // 关闭甲醇泵
                Last_Over_Temp_Flg = 0;
                rt_kprintf("[%d]WHN STOPPING...\n", rt_tick_get()/1000);
                WHN_Ctrl_Mode_Sta = WHN_STOPPING;
            }
        }
    }
}



void WHN_Ctrl_Mode_Running(void)
{
    // 热水器加热状态判断
    WHN_Temp_Up_Check();
    // 点火状态判断
    WHN_Fire_Sta_Check();
    // 手动模式下，温度超温告警
    WHN_Over_Temp_Check1();

    if(EX_TANK_HIGH != Ex_Tank_Level_Get(EX_TANK_NO1))
    {
        rt_kprintf("[%d]WHN Ex Tank LOW:%d!!! %d\n", rt_tick_get()/1000, Ex_Tank_Level_Get(EX_TANK_NO1));
        WHN_Ctrl_Mode_Sta = WHN_STOPPING;
    }
}


void WHN_Ctrl_Mode_Stopping(void)
{
    // 热水器加热状态判断相关标志位清零
    Ctrl_Mode_Start_Flg = 0;
    WHN_Temp_Up_Sta = 0;
    Last_WHN_Temp_Up_Sta = 0;
    Last_WHN_Fire_Failed = 0;

    // 手动模式下，温度超温告警相关标志位清零
    Last_Over_Temp_Flg = 0;
    rt_kprintf("[%d]WHN STOPPING...\n", rt_tick_get()/1000);

    WHN_Func_Sta = 0;

    CH3OH_Pump_Speed_Ctrl(0);       // 关闭甲醇泵
    WHN_Water_Ctrl(0);              // 关闭水泵
    WHN_Ctrl_Mode_Sta = WHN_IDLE;
    rt_kprintf("[%d]WHN_Func Stoped\n", rt_tick_get()/1000);
}


//空闲时，需根据水温控制燃气热水器是否需要启动
void WHN_IDLE_Auto_Func_Check(void)
{
    while(1 == ctu_cfg.WHN_Mode)    // 处于手动模式，并且液位正常
    {
        switch (WHN_Ctrl_Mode_Sta)
        {
            case WHN_IDLE:
                WHN_Ctrl_Auto_Mode_Idle();
                break;
            case WHN_STARTING:
                WHN_Ctrl_Auto_Mode_Starting();
                break;
            case WHN_RUNNING:
                WHN_Ctrl_Mode_Running();
                break;
            case WHN_STOPPING:
                WHN_Ctrl_Mode_Stopping();
                break;
            default:
                break;
        }

        rt_sem_take(&Sem_WHN, 100);
    }
}









void WHN_Func_Check1(void)
{
    while((0 == ctu_cfg.WHN_Mode))    // 处于手动模式，并且液位正常
    {
        switch (WHN_Ctrl_Mode_Sta)
        {
            case WHN_IDLE:
                WHN_Ctrl_Mode_Idle();
                break;
            case WHN_STARTING:
                WHN_Ctrl_Mode_Starting();
                break;
            case WHN_RUNNING:
                WHN_Ctrl_Mode_Running();
                break;
            case WHN_STOPPING:
                WHN_Ctrl_Mode_Stopping();
                break;
            default:
                break;
        }
        rt_sem_take(&Sem_WHN, 100);

    }
}


void Water_Heater_Nano_Thread(void *Para)
{
    rt_sem_init(&Sem_WHN, SEM_WHN_NAME, 0, RT_IPC_FLAG_PRIO);
    rt_thread_mdelay(10000);
    while(1)
    {
        rt_sem_take(&Sem_WHN, 100);

        switch (ctu_cfg.WHN_Mode)
        {
            case 1: // 自动模式
                WHN_IDLE_Auto_Func_Check();
                break;
            case 0: // 手动模式
                // 检测进水口出水口温度
                WHN_Func_Check1();
                break;
            default:
                break;
        }

    }
}



void WHN_Pwr_Ctrl(uint8_t New_Ctrl)
{
    // 自动模式下不允许进行启停控制
    // 手动模式才允许
    if(ctu_cfg.WHN_Mode)
    {
        rt_kprintf("[%d]WHN Auto Ctrl START CMD NO USE\n", rt_tick_get()/1000);
        return ;
    }
    if(New_Ctrl)
    {
        rt_kprintf("[%d]WHN Hand Ctrl START CMD\n", rt_tick_get()/1000);
        WHN_Func_Sta = 1;
    }
    else
    {
        rt_kprintf("[%d]WHN Hand Ctrl STOP CMD\n", rt_tick_get()/1000);
        if((WHN_STARTING == WHN_Ctrl_Mode_Sta) || (WHN_RUNNING == WHN_Ctrl_Mode_Sta))
        {
            WHN_Ctrl_Mode_Sta = WHN_STOPPING;
        }
        WHN_Func_Sta = 0;
    }
    rt_sem_release(&Sem_WHN);
}


uint8_t Get_WHN_Sta(void)
{
    return WHN_Func_Sta;
}
