/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-25     IP155       the first version
 */
#include <drv_common.h>
#include "main_func.h"
#include "user_button.h"
#include "modbus_deal.h"
#include "adc_get.h"
#include "ctu_cfg.h"
#include "dac_ctrl.h"
#include "gpio_ctrl.h"
#include "fault_logic.h"
#include "drv_AiP74HC.h"
#include "event_deal.h"
#include "Pump_Ctrl.h"
#include "Oxygen_Fan_Ctrl.h"
#include "main_func_event.h"

#define DBG_TAG "main_"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>


// 计算N个bit位内有多少个bit值为1
int countBits(void *P, int N) {
    unsigned char *bytes = (unsigned char *)P;
    int count = 0;

    for (int i = 0; i < N; i++) {
        unsigned char byte = bytes[i / 8];  // 获取对应字节
        int bit = (byte >> (i % 8)) & 1;    // 获取对应bit位
        count += bit;                       // 统计bit为1的数量
    }

    return count;
}


/* 等泵压稳定 */
void Wait_Pump_Pressure(void)
{
    LOG_I("Main Func status: STARTING -> Cold start - > Wait_Pump_Pressure");
    while(1)
    {
        // 泵压力大于5.5kg
        if(Sample_Vals.Pump_Pressure > 50+5)
        {
            PUMP_Speed_Ctrl(--ctu_cfg.Pump_Speed);
        }
        // 泵压力小于4.5kg
        else if(Sample_Vals.Pump_Pressure < 50-5)
        {
            PUMP_Speed_Ctrl(++ctu_cfg.Pump_Speed);
        }
        else
        {
            LOG_I("Main Func status: STARTING -> Cold start - > Wait_Pump_Pressure OK :%d", Sample_Vals.Pump_Pressure);
            break ;
        }
        LOG_I("Pump_Pressure = %d", Sample_Vals.Pump_Pressure);
//        rt_thread_mdelay(60*1000);
        if(EVENT_STOP & Wait_Event(EVENT_STOP, RT_EVENT_FLAG_OR, 60*1000))
        {
            break ;
        }
    }
}



// 判断某数值稳定上升
rt_err_t Wait_Data_Steady_Rise(int16_t (*Get_Data)(void), uint16_t Data_Rate, uint16_t Set, void *string)
{
    uint8_t  Data_Bits[10]  = {0};  //80个bit，用于记录本次数据和上次数据的上升和下降情况，1下降，0上升
    uint8_t  Data_Bit_Cnt   = 0;    // 控制已经写到第几个bit
    uint32_t Data_Cnt       = 0;    // 记录比较的次数
    int16_t  Last_Data      = Get_Data(); // 上次采集的数据
    int16_t  This_Data      = 0;   // 这次采集的数据
    LOG_I("Wait %s:%d.%d°", string, Set/Data_Rate, Set%Data_Rate);
    rt_kprintf("%s:%d.%d\n", string, Last_Data/Data_Rate, Last_Data%Data_Rate);
    while(1)
    {
//        rt_thread_mdelay(15000);    // 15s获取一次
        if(EVENT_STOP & Wait_Event(EVENT_STOP, RT_EVENT_FLAG_OR, 15*1000))
        {
            return RT_EOK;  // 返回OK, 仅表示收到停止按钮(如果返回RT_ERROR会触发升温失败的事件)，这里暂时这么处理
        }

        This_Data = Get_Data();
        rt_kprintf("%s:%d.%d\n", string, This_Data/Data_Rate, This_Data%Data_Rate);

        if(This_Data <= Last_Data)
        {
            Data_Bits[Data_Bit_Cnt/8] |= 1 << (Data_Bit_Cnt%8);
        }

        Data_Bit_Cnt = (Data_Bit_Cnt+1)%80;

        Data_Cnt++;

        // 1分钟后开始判断数据是否上升
        uint8_t bit_1_cnt = 0;
        if(Data_Cnt > 4)
        {
            if(Data_Cnt > 80)
            {
                bit_1_cnt = countBits(Data_Bits, 80);
                if(bit_1_cnt > (80*60)/100)
                {
                    //数据上升失败
                    LOG_I("Wait %s %d.%d Failed", string, Set/Data_Rate, Set%Data_Rate);
                    return RT_ERROR;
                }
            }
            else
            {
                bit_1_cnt = countBits(Data_Bits, Data_Bit_Cnt);
                if(bit_1_cnt > (Data_Bit_Cnt*60)/100)
                {
                    //数据上升失败
                    LOG_I("Wait %s %d.%d Failed", string, Set/Data_Rate, Set%Data_Rate);
                    return RT_ERROR;
                }
            }
        }
        Last_Data = This_Data;
        if(This_Data > Set) //数据上升到指定门槛
        {
            LOG_I("Wait %s %d.%d OK", string, Set/Data_Rate, Set%Data_Rate);
            return RT_EOK;
        }
    }
}


uint8_t engine_sta = ENGINE_STA_IDLE;
void Start_Engine(void)
{
    if(ENGINE_STA_IDLE == engine_sta)
    {
        engine_sta = ENGINE_STA_START;
        usSRegHoldBuf[POWER_ON] = 1;
        Main_Func_Event_Send(EVENT_STARTUP);
    }
}
void Stop_Engine(void)
{
    if((ENGINE_STA_RUNNING == engine_sta) || (ENGINE_STA_START == engine_sta))
    {
        engine_sta = ENGINE_STA_CLOSING;
        usSRegHoldBuf[POWER_OFF] = 1;
        Main_Func_Event_Send(EVENT_STOP);
    }
}

void engine_idle_loop(void)
{
    LOG_I("Main Func status: ILDEING...");
    if(EVENT_STARTUP & Wait_Event(EVENT_STARTUP, RT_EVENT_FLAG_OR | RT_EVENT_FLAG_CLEAR, RT_WAITING_FOREVER))
    {
        BEEP_Ctrl(1000);
        LOG_D("Receive start up cmd");
    }
    else
    {
        LOG_E("Start up error");
    }
}

// 装置冷启动实时值
uint16_t Pump_Speed = 0;
uint8_t Oxygen_Fan_Speed = 0;
uint8_t Cold_Start_Step[64] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 24};
uint8_t Hot_Start_Step[64]  = {0, 2, 3, 4, 5, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,};

/* start_flg 1:冷启动，2:热启动 */
rt_err_t Engin_Start_Up(uint8_t start_flg)
{
    uint8_t start_cnt = 0;
    uint8_t *pStart_Step = NULL;

    Pump_Speed          = ctu_cfg.Pump_Speed;
    Oxygen_Fan_Speed    = ctu_cfg.Oxygen_Fan_Speed;
    if(1 == start_flg)
    {
        // 冷启动
        pStart_Step         = Cold_Start_Step;
    }
    else
    {
        // 热启动
        pStart_Step         = Hot_Start_Step;
    }
    while(1)
    {
        switch (pStart_Step[start_cnt])
        {
            case 0:
                PUMP_Speed_Ctrl(Pump_Speed);    // 打开水泵
                break;
            case 1:
                COLD_SV_Ctrl(SET);              // 打开冷加热电磁阀
                break;
            case 2:
                FIRE_Ctrl(FIRE_EN_5S_DIS_15S, 0);// 打开点火器
                break;
            case 3:
                Wait_Event(EVENT_STOP, RT_EVENT_FLAG_OR, 10*1000);        // 延时20s
                break;
            case 4:
                Oxygen_Fan_Ctrl(Oxygen_Fan_Speed);  // 打开制氧风扇
                break;
            case 5:
                while((Oxygen_Fan_Speed+10) < 80)
                {
                    // 每10s增加10%的风速
                    Wait_Event(EVENT_STOP, RT_EVENT_FLAG_OR, 10*1000);
                    Oxygen_Fan_Speed += 10;
                    Oxygen_Fan_Ctrl(Oxygen_Fan_Speed);
                }
                Wait_Event(EVENT_STOP, RT_EVENT_FLAG_OR, 10*1000);
                Oxygen_Fan_Speed = 80;
                Oxygen_Fan_Ctrl(Oxygen_Fan_Speed);
                break;
            case 6:
                Pump_Speed -= 2;
                PUMP_Speed_Ctrl(Pump_Speed);
                // 等重整器的温度升高到100℃
                if(RT_EOK != Wait_Data_Steady_Rise(Get_Burn_Temp, 100, 10000, "Burn Temp"))
                {
                    //升温失败，执行停机流程
                    Fault_Status.Burn_Temp_UP_1_Fail = 1;
                    post_cache_event(ETP_BURN_TEMP_UP_1_FAIL, SET, RT_NULL);
                }
                break;
            case 7:
            {

                // 升高到100℃，增加进液量
                uint8_t i = 0;
                while(i--)
                {
                    Pump_Speed -= 1;
                    PUMP_Speed_Ctrl(Pump_Speed);
//                    rt_thread_mdelay(120 * 1000);
                    Wait_Event(EVENT_STOP, RT_EVENT_FLAG_OR, 120*1000);
                }
            }
                break;
            case 8:
                FIRE_Ctrl(FIRE_EN_5S_DIS_15S, 0); // 点火器按照点火30S停止5min来
                break;
            case 9:
                // 等重整器的温度升高到230℃
                if(RT_EOK != Wait_Data_Steady_Rise(Get_Burn_Temp, 100, 28000, "Burn Temp"))
                {
                    //升温失败，执行停机流程
                    Fault_Status.Burn_Temp_UP_2_Fail = 1;
                    post_cache_event(ETP_BURN_TEMP_UP_2_FAIL, SET, RT_NULL);
                    return RT_ERROR;
                }
                break;
            case 10:
                Pump_Speed += 8;
                PUMP_Speed_Ctrl(Pump_Speed);
                COLD_SV_Ctrl(RESET);    // 关闭冷加热电磁阀
                break;
            case 11:
                REFORMER_SV_Ctrl(SET);  // 打开重整器电磁阀
                break;
            case 12:
                FIRE_Ctrl(FIRE_EN_5S_DIS_15S, 3); // 点火器运行3次
                break;
            case 13:
                Pump_Speed += 0;
                PUMP_Speed_Ctrl(Pump_Speed);
                break;
            case 14:
//                rt_thread_mdelay(2*60*1000);
                Wait_Event(EVENT_STOP, RT_EVENT_FLAG_OR, 2*60*1000);
                break;
            case 15:
                Wait_Pump_Pressure();   /* 等泵压稳定在5kg */
                break;
            case 16:
                /* 等气压稳定 */
                if(RT_EOK != Wait_Data_Steady_Rise(Get_Air_Pressure, 10, 450, "Air Pressure"))
                {
                    //气压升高失败，执行停机流程
                    Fault_Status.Air_Pressure_UP_Fail = 1;
                    post_cache_event(ETP_AIR_PRESSURE_UP_FAIL, SET, RT_NULL);
                    return RT_ERROR;
                }
                break;
            case 17:
                AIR_INLET_Ctrl(SET);    // 打开进气电磁阀
                break;
            case 18:
                AIR_ELEC_OUTLET_Ctrl(SET);  // 打开泄压电磁阀
                break;
            case 19:
//                rt_thread_mdelay(5*1000);
                Wait_Event(EVENT_STOP, RT_EVENT_FLAG_OR, 5*1000);
                break;
            case 20:
                AIR_ELEC_OUTLET_Ctrl(RESET);// 关闭泄压电磁阀
                break;
            case 21:
                Ampere_Ctrl(AMPERE_12S_CTRL);// 泄压阀和安培秒电磁阀控制
                break;
            case 22:
                // 等电堆电压上升
                if(RT_EOK != Wait_Data_Steady_Rise(Get_Elec_U, 100, 4800, "Elec_U"))
                {
                    // 电压上升失败，执行停机流程
                    Fault_Status.Elec_U_UP_Fail = 1;
                    post_cache_event(ETP_ELEC_U_UP_FAIL, SET, RT_NULL);
                    return RT_ERROR;
                }
                break;
            case 23:
                DC_OUT_Ctrl(SET);   // 打开直流接触器
                return RT_EOK;
                break;
            case 24:
                return RT_EOK;
            case 48:    // 停机
                return RT_ERROR;
                break;
            default:
                rt_kprintf("Engin_Start_Up Running failed, start_step = %d\n", start_cnt);
                return RT_ERROR;
                break;
        }
        if(EVENT_STOP & Wait_Event(EVENT_STOP, RT_EVENT_FLAG_OR | RT_EVENT_FLAG_CLEAR, 0))
        {
            start_cnt = 48;
            pStart_Step[start_cnt] = 48;
        }
        else
        {
            start_cnt++;
        }
    }
}



rt_err_t Cold_Start_Up(void)
{
    LOG_I("Main Func status: STARTING -> Cold start");
    Pump_Speed          = ctu_cfg.Pump_Speed;
    Oxygen_Fan_Speed    = ctu_cfg.Oxygen_Fan_Speed;
    // 打开水泵
    PUMP_Speed_Ctrl(Pump_Speed);
    // 打开冷加热电磁阀
    COLD_SV_Ctrl(SET);
    // 打开点火器
    FIRE_Ctrl(FIRE_EN_5S_DIS_15S, 0);
    // 延时20s
    rt_thread_mdelay(20000);
    // 打开制氧风扇
    Oxygen_Fan_Ctrl(Oxygen_Fan_Speed);
    LOG_I("Main Func status: STARTING -> Cold start - > OXYGEN Ctrl UP");
    while((Oxygen_Fan_Speed+10) < 100)
    {
        // 每10s增加10%的风速
        rt_thread_mdelay(10000);
        Oxygen_Fan_Speed += 10;
        Oxygen_Fan_Ctrl(Oxygen_Fan_Speed);
    }
    rt_thread_mdelay(10000);
    Oxygen_Fan_Speed = 100;
    Oxygen_Fan_Ctrl(Oxygen_Fan_Speed);

    // 等重整器的温度升高到100℃
    if(RT_EOK != Wait_Data_Steady_Rise(Get_Burn_Temp, 10, 1000, "Burn Temp"))
    {
        //升温失败，执行停机流程
        Fault_Status.Burn_Temp_UP_1_Fail = 1;
        post_cache_event(ETP_BURN_TEMP_UP_1_FAIL, SET, RT_NULL);
        return RT_ERROR;
    }
    // 升高到100℃，增加进液量
    uint8_t i = 3;
    while(i--)
    {
        Pump_Speed += 1;
        PUMP_Speed_Ctrl(Pump_Speed);
        rt_thread_mdelay(120 * 1000);
    }
    // 点火器按照点火30S停止5min来
    FIRE_Ctrl(FIRE_EN_5S_DIS_15S, 0);

    // 等重整器的温度升高到230℃
    if(RT_EOK != Wait_Data_Steady_Rise(Get_Burn_Temp, 10, 2300, "Burn Temp"))
    {
        //升温失败，执行停机流程
        Fault_Status.Burn_Temp_UP_2_Fail = 1;
        post_cache_event(ETP_BURN_TEMP_UP_2_FAIL, SET, RT_NULL);
        return RT_ERROR;
    }

    // 关闭冷加热电磁阀
    COLD_SV_Ctrl(RESET);
    // 打开重整器电磁阀
    REFORMER_SV_Ctrl(SET);
    // 点火器运行3次
    FIRE_Ctrl(FIRE_EN_5S_DIS_15S, 3);

    Pump_Speed = 23;
    PUMP_Speed_Ctrl(Pump_Speed);

    rt_thread_mdelay(2*60*1000);
    /* 等泵压稳定在5kg */
    Wait_Pump_Pressure();

    /* 等气压稳定 */
    if(RT_EOK != Wait_Data_Steady_Rise(Get_Air_Pressure, 10, 450, "Air Pressure"))
//    if(RT_EOK != Wait_Air_Pressure(4500))
    {
        //气压升高失败，执行停机流程
        Fault_Status.Air_Pressure_UP_Fail = 1;
        post_cache_event(ETP_AIR_PRESSURE_UP_FAIL, SET, RT_NULL);
        return RT_ERROR;
    }
    // 打开进气电磁阀
    AIR_INLET_Ctrl(SET);
    // 打开泄压电磁阀
    AIR_ELEC_OUTLET_Ctrl(SET);
    rt_thread_mdelay(5*1000);
    AIR_ELEC_OUTLET_Ctrl(RESET);

    // 泄压阀和安培秒电磁阀控制
    Ampere_Ctrl(AMPERE_12S_CTRL);

    // 等电堆电压上升
    if(RT_EOK != Wait_Data_Steady_Rise(Get_Elec_U, 100, 4800, "Elec_U"))
    {
        // 电压上升失败，执行停机流程
        Fault_Status.Elec_U_UP_Fail = 1;
        post_cache_event(ETP_ELEC_U_UP_FAIL, SET, RT_NULL);
        return RT_ERROR;
    }
    // 打开直流接触器
    DC_OUT_Ctrl(SET);
    return RT_EOK;
}

rt_err_t Hot_Start_Up(void)
{
    LOG_I("Main Func status: STARTING -> Hot start");
    Pump_Speed          = ctu_cfg.Pump_Speed;
    Oxygen_Fan_Speed    = ctu_cfg.Oxygen_Fan_Speed;
    // 打开水泵
    Pump_Speed = 20;
    PUMP_Speed_Ctrl(Pump_Speed);
    // 打开重整器电磁阀
    REFORMER_SV_Ctrl(SET);
    // 打开点火器
    FIRE_Ctrl(FIRE_EN_5S_DIS_15S, 0);

    // 延时20s
    rt_thread_mdelay(20000);
    // 打开制氧风扇
    Oxygen_Fan_Ctrl(Oxygen_Fan_Speed);
    LOG_I("Main Func status: STARTING -> Cold start - > OXYGEN Ctrl UP");
    while((Oxygen_Fan_Speed+10) < 100)
    {
        // 每10s增加10%的风速
        rt_thread_mdelay(10000);
        Oxygen_Fan_Speed += 10;
        Oxygen_Fan_Ctrl(Oxygen_Fan_Speed);
    }
    rt_thread_mdelay(10000);
    Oxygen_Fan_Speed = 100;
    Oxygen_Fan_Ctrl(Oxygen_Fan_Speed);

    // 点火器按照点火30S停止5min来
    FIRE_Ctrl(FIRE_EN_5S_DIS_15S, 0);

    // 等重整器的温度升高到230℃
    if(RT_EOK != Wait_Data_Steady_Rise(Get_Burn_Temp, 10, 2300, "Burn Temp"))
    {
        //升温失败，执行停机流程
        Fault_Status.Burn_Temp_UP_2_Fail = 1;
        post_cache_event(ETP_BURN_TEMP_UP_2_FAIL, SET, RT_NULL);
        return RT_ERROR;
    }

    // 点火器运行3次
    FIRE_Ctrl(FIRE_EN_5S_DIS_15S, 3);

    Pump_Speed = 23;
    PUMP_Speed_Ctrl(Pump_Speed);

    rt_thread_mdelay(2*60*1000);
    /* 等泵压稳定在5kg */
    Wait_Pump_Pressure();

    /* 等气压稳定 */
    if(RT_EOK != Wait_Data_Steady_Rise(Get_Air_Pressure, 10, 450, "Air Pressure"))
//    if(RT_EOK != Wait_Air_Pressure(4500))
    {
        //气压升高失败，执行停机流程
        Fault_Status.Air_Pressure_UP_Fail = 1;
        post_cache_event(ETP_AIR_PRESSURE_UP_FAIL, SET, RT_NULL);
        return RT_ERROR;
    }
    // 打开进气电磁阀
    AIR_INLET_Ctrl(SET);
    // 打开泄压电磁阀
    AIR_ELEC_OUTLET_Ctrl(SET);
    rt_thread_mdelay(5*1000);
    AIR_ELEC_OUTLET_Ctrl(RESET);

    // 泄压阀和安培秒电磁阀控制
    Ampere_Ctrl(AMPERE_12S_CTRL);

    // 等电堆电压上升
    if(RT_EOK != Wait_Data_Steady_Rise(Get_Elec_U, 100, 4800, "Elec_U"))
    {
        // 电压上升失败，执行停机流程
        Fault_Status.Elec_U_UP_Fail = 1;
        post_cache_event(ETP_ELEC_U_UP_FAIL, SET, RT_NULL);
        return RT_ERROR;
    }
    // 打开直流接触器
    DC_OUT_Ctrl(SET);

    return RT_EOK;
}

void engine_start_loop(void)
{
    LOG_I("Main Func status: STARTING...");
//    uint8_t sta = 0;
    if((240 < Sample_Vals.Reference_Vol) && (Sample_Vals.Reference_Vol < 260))
    {
        if(Sample_Vals.Burn_Temp > 23000)    // 热启动
        {
//            if(RT_EOK == Cold_Start_Up())
            if(RT_EOK == Engin_Start_Up(2))
            {
                LOG_I("Main Func status: STARTING -> Hot start OK");
                engine_sta = ENGINE_STA_RUNNING;
            }
            else
            {
                // 执行停机
                LOG_I("Main Func status: STARTING -> Hot start FAILED!!!");
                engine_sta = ENGINE_STA_CLOSING;
            }
        }
        else
        {
            // 冷启动
//            if(RT_EOK == Cold_Start_Up())
            if(RT_EOK == Engin_Start_Up(1))
            {
                LOG_I("Main Func status: STARTING -> Cold start OK");
                engine_sta = ENGINE_STA_RUNNING;
            }
            else
            {
                // 执行停机
                LOG_I("Main Func status: STARTING -> Cold start FAILED!!!");
                engine_sta = ENGINE_STA_CLOSING;
            }
        }
    }
    else
    {
        //TODO 启动异常
    }
}

void engine_running_loop(void)
{
    LOG_I("Main Func status: RUNNING...");
    if(EVENT_STOP & Wait_Event(EVENT_STOP, RT_EVENT_FLAG_OR | RT_EVENT_FLAG_CLEAR, RT_WAITING_FOREVER))
    {
        LOG_D("Receive stop cmd\n");
    }
}

void engine_stoping_loop(void)
{
    LOG_I("Main Func status: CLOSING...");
    usSRegHoldBuf[POWER_ON] = 0;
    usSRegHoldBuf[POWER_OFF] = 0;
    // 关闭水泵
    PUMP_Speed_Ctrl(0);
    // 关闭冷加热电磁阀
    COLD_SV_Ctrl(RESET);
    // 关闭重整器电磁阀
    REFORMER_SV_Ctrl(RESET);
    // 关闭进气电磁阀
    AIR_INLET_Ctrl(RESET);
    // 打开泄压电磁阀
    AIR_ELEC_OUTLET_Ctrl(SET);
    // 点火器按照点火1分钟，停止5分钟进行
    FIRE_Ctrl(FIRE_EN_5S_DIS_15S, 0);
    // 风扇继续运行10分钟
    Oxygen_Fan_Ctrl(ctu_cfg.Oxygen_Fan_Speed);
    rt_thread_mdelay(10*60*1000);

    // 关闭点火器
    FIRE_Ctrl(FIRE_CLOSE, 0);
    // 关闭直流接触器
    AIR_ELEC_OUTLET_Ctrl(RESET);
    Oxygen_Fan_Ctrl(0);
    engine_sta = ENGINE_STA_IDLE;
}


void main_func_thread_entry(void* p)
{
    LOG_I("Main Func Entry");
    Main_Func_Event_Init();
    while(1)
    {
        switch (engine_sta)
        {
            case ENGINE_STA_IDLE:
                engine_idle_loop();
                break;
            case ENGINE_STA_START:
                engine_start_loop();
                break;
            case ENGINE_STA_RUNNING:
                engine_running_loop();
                break;
            case ENGINE_STA_CLOSING:
                engine_stoping_loop();
                break;
            default:
                break;
        }
        rt_thread_mdelay(10);
    }
}

