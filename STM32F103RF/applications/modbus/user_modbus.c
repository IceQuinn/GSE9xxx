/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-21     IP155       the first version
 */
#define DBG_TAG "modbus_service"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>

#include <time.h>
#include <string.h>
#include <rtthread.h>
#include <rtdevice.h>
//#include "drv_common.h"

#include "user_modbus.h"
#include "ctu_cfg.h"
#include "modbus_deal.h"
#include "sys.h"
#include "event_deal.h"
#include "user_common.h"
#include "ctu_cfg.h"
#include "adc_get.h"
#include "Air_Pressure.h"
#include "fault_logic.h"
#include "fault_cfg.h"
#include "drv_AiP74HC.h"
#include "TM74HC_Ctrl.h"
#include "Pump_Ctrl.h"
#include "Pile_Fan_Ctrl.h"
#include "gpio_ctrl.h"
#include "Oxygen_Fan_Ctrl.h"
#include "ko.h"
#include "whn_water_ctrl.h"
#include "CH3OH_pump_ctrl.h"
#include "water_heater_nano.h"
#include "CH3OH_add_pump.h"
#include "CH3OH_pump_ctrl.h"
#include "user_rtc.h"



/* 用来表示拓扑识别的高两位 */
uint16_t g_val_variety = 0;
void set_variety(void)
{
    g_val_variety++;
}


extern void Start_Engine(void);
extern void Stop_Engine(void);
extern uint8_t  WHN_Fire_Failed_Flg;
void modbus_val_set(uint16_t idx, int32_t val)
{
    rt_kprintf("Modbus write Addr = %d, Val = %d\n", idx, val);
    switch(idx)
    {
    case PUMP_PWR:
        PUMP_PWR_Ctrl(val);
        break;
    case PUMP_CTRL_SPEED:
        PUMP_Speed_Ctrl(val);
        break;

    case YEAR:              // 年
        set_year(val);
        break;
    case MONTH:              // 月
        set_month(val);
        break;
    case DAY:              // 日
        set_day(val);
        break;
    case HOUR:              // 时
        set_hour(val);
        break;
    case MIN:              // 分
        set_min(val);
        break;
    case SEC:              // 秒
        set_sec(val);
        break;


    case CH3OH_USED:              // 甲醇总消耗量
        CH3OH_cfg.CH3OH_Used = val;
        CH3OH_Para_save();
        break;
    case WHN_MODE:              // 热水器模式控制
        ctu_cfg.WHN_Mode = val;
        ctu_cfg_save();
        break;
    case WHN_PWR_CTRL:          // 热水器启动/停止
        WHN_Pwr_Ctrl(val);
        break;
    case WHN_WATER_PWR_CTRL:    // 热水器水泵开关
        WHN_Water_Ctrl(val);
        break;
    case CH3OH_PWR_CTRL:        // 热水器甲醇泵电源开关
        CH3OH_Pump_Pwr_Ctrl(val);
        break;
    case CH3OH_SPEED_CTRL:      // 热水器甲醇泵速度控制
        CH3OH_Pump_Speed_Ctrl(val);
        break;
    case WHN_START_TEMP1_SET:      // 启动加热温度定值
        ctu_cfg.WHN_Cold_Start_Temp = val;
        ctu_cfg_save();
        break;
    case WHN_STOPT_TEMP1_SET:      // 停止加热温度定值
        ctu_cfg.WHN_Cold_Stop_Temp = val;
        ctu_cfg_save();
        break;
    case START_PUMP_RATE:      // 启动时甲醇泵泵控
        CH3OH_cfg.Start_Pump_Rate = val;
        CH3OH_Para_save();
        break;
    case START_PUMP_WAIT:      // 打开甲醇泵后等多久开启水泵
        CH3OH_cfg.Start_Pemp_Wait = val;
        CH3OH_Para_save();
        break;
    case CH3OH_USED_MIN:      // 每分钟甲醇使用量，单位g
        CH3OH_cfg.CH3OH_Used_Min = val;
        CH3OH_Para_save();
        break;
    case CH3OH_USED_TIME:      // 甲醇泵使用时间
        CH3OH_cfg.CH3OH_Used_Time = val;
        CH3OH_Para_save();
        break;
    case WHN_AUTO_FIRE_FALIED_FLG_RST:      // 自动模式下点火失败复位
        WHN_Fire_Failed_Flg = 0;
        break;


    case POWER_ON:
        Start_Engine();
        break;
    case POWER_OFF:
        Stop_Engine();
        break;
    case POWER_STOP:
        break;
    case PUMP_PWR_CTRL:
        PUMP_PWR_Ctrl(val);
        break;
    case PUMP_SPEED_CTRL:
        PUMP_Speed_Ctrl(val);
        break;
    case COLD_SV:
        COLD_SV_Ctrl(val);
        break;
    case REFORMER_SV:
        REFORMER_SV_Ctrl(val);
        break;
    case FIRE_MODE_CTRL:
        FIRE_Ctrl(val, 0);
        break;
    case OXYGEN_FAN_CTRL:
        OXYGEN_PWR_Ctrl(val);
        break;
    case OXYGEN_FAN_SPEED:
        Oxygen_Fan_Ctrl(val);
        break;
    case AIR_OUTLET_CTRL:
        AIR_OUTLET_Ctrl(val);
        break;
    case AIR_INLET_CTRL:
        AIR_INLET_Ctrl(val);
        break;
    case AIR_ELEC_OUTLET_CTRL:
        AIR_ELEC_OUTLET_Ctrl(val);
        break;
    case AIR_ELEC_AMPERE_CTRL:
        Ampere_Ctrl(val);
        break;
    case ELEC_FAN_CTRL:
        PILE_PWR_Ctrl(val);
        break;
    case PILE_FAN_SPEED:
        PILE_Fan_Ctrl(val);
        break;
    case DC_OUT_CTRL:
        DC_OUT_Ctrl(val);
        break;
    case KO1:  case KO2:  case KO3:  case KO4:
    case KO5:  case KO6:  case KO7:  case KO8:
    case KO9:  case KO10: case KO11: case KO12:
    case KO13: case KO14: case KO15: case KO16:
        Set_KO_N(idx, val);
        break;

    default:
        break;
    }
}

void modbus_check_val(void)
{
}



void GSE8620_ModBus_service(void)
{
    usSRegHoldBuf[EX_TANK_UP_H]         = Ex_Tank_Level_Get(EX_TANK_NO1);   // 循环水箱
    usSRegHoldBuf[EX_TANK_DOWN_H]       = Ex_Tank_Level_Get(EX_TANK_NO2);   // 生活水箱
    usSRegHoldBuf[EX_TANK_UP_TEMP1]     = Sample_Vals.Ex_Tank_Temp1;		// 循环水箱温度
//    usSRegHoldBuf[EX_TANK_UP_TEMP2]     = Sample_Vals.Ex_Tank_Temp1;        // 循环水箱温度
    usSRegHoldBuf[EX_TANK_DOWN_TEMP1]   = Sample_Vals.Ex_Tank_Temp2;        // 生活水箱温度
//    usSRegHoldBuf[EX_TANK_DOWN_TEMP2]   = Sample_Vals.Ex_Tank_Temp2;        // 生活水箱温度
    usSRegHoldBuf[EX_WATER_INLET_TEMP]  = Sample_Vals.Ex_Tank_Temp3;		// 燃氢进水口温度
    usSRegHoldBuf[EX_WATER_OUTLET_TEMP] = Sample_Vals.Ex_Tank_Temp4;        // 燃氢出水口温度

    usSRegHoldBuf[INT_TANK_H]           = Sample_Vals.Int_tank_H;           // 内置水箱液位
    usSRegHoldBuf[PUMP_PWR]             = Get_Pump_Pwr();                   // 水泵电源状态
    usSRegHoldBuf[PUMP_CTRL_SPEED]      = Get_Pump_Ctrl_Val();              // 水泵控制速度
    usSRegHoldBuf[PUMP_FEEDBACK_SPEED]  = Get_Pump_Feedback();              // 水泵反馈速度
    usSRegHoldBuf[PUMP_PRESSURE]        = Sample_Vals.Pump_Pressure;        // 甲醇管道压力

    usSRegHoldBuf[COLD_SV_STA]          = Get_COLD_SV();                    // 冷加热电磁阀状态
    usSRegHoldBuf[REFORMER_SV_STA]      = Get_REFORMER_SV();                // 重整器电磁阀状态
    usSRegHoldBuf[FIRE_STA]             = Get_FIRE();                       // 点火器状态
    usSRegHoldBuf[FIRE_MODE]            = Get_FIRE_Mode();                  // 点火器工作模式

    usSRegHoldBuf[OXYGEN_FAN_PWR]       = Get_OXYGEN_PWR();                 // 制氧风扇电源
    usSRegHoldBuf[OXYGEN_FAN_CTRL_SPEED]= Get_Oxygen_Fan_Speed();           // 制氧风扇控制速度
    usSRegHoldBuf[OXYGEN_FAN_FEEDBACK_SPEED]= 0;                            // 制氧风扇反馈速度

    usSRegHoldBuf[REFORMER_TEMP1]       = Sample_Vals.Burn_Temp1;			// 重整器温度1
    usSRegHoldBuf[REFORMER_TEMP2]       = Sample_Vals.Burn_Temp2;           // 重整器温度2
    usSRegHoldBuf[REFORMER_TEMP3]       = Sample_Vals.Burn_Temp3;           // 重整器温度3
    usSRegHoldBuf[REFORMER_TEMP4]       = Sample_Vals.Burn_Temp4;           // 重整器温度4
    usSRegHoldBuf[REFORMER_TEMP]        = Sample_Vals.Burn_Temp;			// 重整器温度，4路合为1路

    usSRegHoldBuf[HYDROGEN_PRESSURE]    = Sample_Vals.Air_Pressure;         // 氢气气压
    usSRegHoldBuf[AIR_OUTLET_STA]       = Get_AIR_OUTLET();                 // 出气电磁阀状态
    usSRegHoldBuf[AIR_INLET_STA]        = Get_AIR_INLET();                  // 进气电磁阀状态
    usSRegHoldBuf[AIR_ELEC_OUTLET_STA]  = Get_AIR_ELEC_OUTLET();            // 泄压电磁阀状态
	usSRegHoldBuf[AIR_ELEC_OUTLET_CNT]	= Air_Pressure.Pressure_Relief_Cnt;	// 泄压次数
	usSRegHoldBuf[AIR_ELEC_AMPERE_STA]  = Get_AIR_ELEC_AMPERE();            // 安培秒电磁阀状态
	usSRegHoldBuf[AIR_ELEC_AMPERE_MODE] = Get_AIR_ELEC_AMPERE_Mode();       // 安培秒电磁阀模式

	usSRegHoldBuf[ELEC_TEMP1]           = Sample_Vals.Elec_Temp1;            // 电堆温度1
	usSRegHoldBuf[ELEC_TEMP2]           = Sample_Vals.Elec_Temp2;            // 电堆温度2
	usSRegHoldBuf[ELEC_TEMP]            = Sample_Vals.Elec_Temp;            // 总电堆温度
	usSRegHoldBuf[PILE_PWR]            = Get_PILE_PWR();                    // 离心风机电源
	usSRegHoldBuf[PILE_CTRL_SPEED]     = Get_Pile_Fan_Speed();              // 离心风机控制速度
	usSRegHoldBuf[PILE_FEEDBACK_SPEED] = 0;                                 // 离心风机反馈速度

    usSRegHoldBuf[ELEC_U]	            = Sample_Vals.Elec_U;             	// 电堆电压
    usSRegHoldBuf[ELEC_I]	            = Sample_Vals.Elec_I;             	// 电堆电流
    usSRegHoldBuf[ELEC_POWER]           = 0;                                // 电堆功率
    usSRegHoldBuf[DC_OUT]               = Get_DC_OUT();                     // 直流接触器状态
    usSRegHoldBuf[DAILY_ENERGY]	        = 0;                            	// 日发电量
    usSRegHoldBuf[ALL_ENERGY]	        = 0;                            	// 累计发电量

    time_t now;
    now = time(RT_NULL);
    usSRegHoldBuf[TIME]	                = now;                   		 	// 运行时间
    usSRegHoldBuf[TIME__]               = now >> 16;                        // 运行时间
    struct tm *p_tm;
    p_tm = localtime(&now);
    usSRegHoldBuf[YEAR]                 = 2000 + p_tm->tm_year - 100;  //年
    usSRegHoldBuf[MONTH]                = p_tm->tm_mon + 1;            //月
    usSRegHoldBuf[DAY]                  = p_tm->tm_mday;               //日
    usSRegHoldBuf[HOUR]                 = p_tm->tm_hour;               //时
    usSRegHoldBuf[MIN]                  = p_tm->tm_min;                //分
    usSRegHoldBuf[SEC]                  = p_tm->tm_sec;                //秒

    usSRegHoldBuf[CH3OH_USED]   = CH3OH_cfg.CH3OH_Used >> 0;                   // 甲醇总消耗量
    usSRegHoldBuf[CH3OH_USED__] = CH3OH_cfg.CH3OH_Used >> 16;

    usSRegHoldBuf[WHN_MODE] = ctu_cfg.WHN_Mode;                         // 燃气热水器模式控制
    usSRegHoldBuf[WHN_PWR_CTRL] = Get_WHN_Sta();                        // 燃气热水器运行状态
    usSRegHoldBuf[WHN_WATER_PWR_CTRL] = Get_WHN_Pwr();                  // 热水器水泵开关
    usSRegHoldBuf[CH3OH_PWR_CTRL]       = Get_CH3OH_Pump_Pwr();         // 热水器甲醇泵电源开关
    usSRegHoldBuf[CH3OH_SPEED_CTRL]     = Get_CH3OH_Pump_Ctrl_Val();    // 热水器甲醇泵速度控制
    usSRegHoldBuf[CH3OH_FEEDBACK_SPEED] = Get_CH3OH_Pump_Feedback();    // 热水器甲醇泵速度反馈
    usSRegHoldBuf[WHN_START_TEMP1_SET]  = ctu_cfg.WHN_Cold_Start_Temp;  // 启动加热温度定值
    usSRegHoldBuf[WHN_STOPT_TEMP1_SET]  = ctu_cfg.WHN_Cold_Stop_Temp;   // 停止加热温度定值

    extern uint8_t  WHN_Temp_Up_Sta;
    extern uint8_t  WHN_Fire_Failed;
    usSRegHoldBuf[WATER_HEATER_DO_STA] = WHN_Temp_Up_Sta;    // 热水器加热状态
    usSRegHoldBuf[WATER_HEATER_DO_FAILED] = WHN_Fire_Failed;    // 点火失败

    usSRegHoldBuf[APP_VER]              = g_app_version.build_number;    // 软件版本号

    usSRegHoldBuf[START_PUMP_RATE]      = CH3OH_cfg.Start_Pump_Rate;    // 启动时甲醇泵泵控
    usSRegHoldBuf[START_PUMP_WAIT]      = CH3OH_cfg.Start_Pemp_Wait;    // 打开甲醇泵后等多久开启水泵

    usSRegHoldBuf[CH3OH_USED_MIN]       = CH3OH_cfg.CH3OH_Used_Min;    // 每分钟甲醇使用量，单位g
    usSRegHoldBuf[CH3OH_USED_TIME]      = CH3OH_cfg.CH3OH_Used_Time >> 0;    // 甲醇泵使用时间
    usSRegHoldBuf[CH3OH_USED_TIME__]    = CH3OH_cfg.CH3OH_Used_Time >> 16;

    usSRegHoldBuf[WHN_AUTO_FIRE_FALIED_FLG]    = WHN_Fire_Failed_Flg;

    // 信号量
    usSRegHoldBuf[SIGNAL_BITS1]	= Fault_Status.Signal_Bits1;  	// 信号量字节1
    usSRegHoldBuf[SIGNAL_BITS2]	= Fault_Status.Signal_Bits2;	// 信号量字节2
    usSRegHoldBuf[SIGNAL_BITS3]	= Fault_Status.Signal_Bits3;	// 信号量字节3
    usSRegHoldBuf[SIGNAL_BITS4]	= 0;           					// 信号量字节4，系统状态
    usSRegHoldBuf[SIGNAL_BITS5]	= 0;           					// 信号量字节5，开入开出

    // 控制量
#if 1
//    usSRegHoldBuf[POWER_ON]	        = 0;		// 运行
//    usSRegHoldBuf[POWER_OFF]	    = 0;        // 停止
//    usSRegHoldBuf[POWER_STOP]	    = 0;        // 紧急停止
    usSRegHoldBuf[PUMP_PWR_CTRL]	= Get_Pump_Pwr();               // 水泵电源控制
    usSRegHoldBuf[PUMP_SPEED_CTRL]  = Get_Pump_Ctrl_Val();          // 水泵速度控制
    usSRegHoldBuf[COLD_SV]	        = Get_COLD_SV();      	        // 冷加热电磁阀
    usSRegHoldBuf[REFORMER_SV]	    = Get_REFORMER_SV();      	    // 重整器电磁阀
//    usSRegHoldBuf[FIRE_CTRL]	    = Get_FIRE();      	            // 点火器
    usSRegHoldBuf[FIRE_MODE_CTRL]   = Get_FIRE_Mode();              // 点火器模式控制
    usSRegHoldBuf[OXYGEN_FAN_CTRL]	= Get_OXYGEN_PWR();             // 制氧风机电源控制
    usSRegHoldBuf[OXYGEN_FAN_SPEED] = Get_Oxygen_Fan_Speed();       // 制氧风扇速度控制
    usSRegHoldBuf[AIR_OUTLET_CTRL]	= Get_AIR_OUTLET();             // 出气电磁阀控制
    usSRegHoldBuf[AIR_INLET_CTRL]	= Get_AIR_INLET();      	    // 进气电磁阀控制
    usSRegHoldBuf[AIR_ELEC_OUTLET_CTRL]	= Get_AIR_ELEC_OUTLET();   	// 泄压电磁阀控制
    usSRegHoldBuf[AIR_ELEC_AMPERE_CTRL]	= Get_AIR_ELEC_AMPERE();   	// 安培秒电磁阀控制
    usSRegHoldBuf[ELEC_FAN_CTRL]	= Get_PILE_PWR();     	        // 离心风机控制
    usSRegHoldBuf[PILE_FAN_SPEED]   = Get_Pile_Fan_Speed();         // 离心风机速度
    usSRegHoldBuf[DC_OUT_CTRL]	    = Get_DC_OUT();      	        // 直流接触器
    usSRegHoldBuf[KO1]	= User_GPIO_Get(HEATER1);                    // 开出1
    usSRegHoldBuf[KO2]	= User_GPIO_Get(HEATER2);                    // 开出2
    usSRegHoldBuf[KO3]	= User_GPIO_Get(HEATER3);                    // 开出3
    usSRegHoldBuf[KO4]	= User_GPIO_Get(HEATER4);                    // 开出4
    usSRegHoldBuf[KO5]	= User_GPIO_Get(HEATER5);                    // 开出5
    usSRegHoldBuf[KO6]	= User_GPIO_Get(HEATER6);                    // 开出6
    usSRegHoldBuf[KO7]	= User_GPIO_Get(HEATER7);                    // 开出7
    usSRegHoldBuf[KO8]	= User_GPIO_Get(HEATER8);                    // 开出8
    usSRegHoldBuf[KO9]	= User_GPIO_Get(HEATER9);                    // 开出9
    usSRegHoldBuf[KO10]	= User_GPIO_Get(HEATER10);                    // 开出10
    usSRegHoldBuf[KO11]	= User_GPIO_Get(HEATER11);                    // 开出11
    usSRegHoldBuf[KO12]	= User_GPIO_Get(HEATER12);                    // 开出12
    usSRegHoldBuf[KO13]	= User_GPIO_Get(HEATER13);                    // 开出13
    usSRegHoldBuf[KO14]	= User_GPIO_Get(HEATER14);                    // 开出14
    usSRegHoldBuf[KO15]	= User_GPIO_Get(HEATER15);                    // 开出15
    usSRegHoldBuf[KO16]	= User_GPIO_Get(HEATER16);                    // 开出16

#endif
    // 定值
    usSRegHoldBuf[FUNC_REFORMER_H_WARN1]	= Fault_Cfg.func_reformer_h_warn1 ;	// 重整器超温1级告警投退
    usSRegHoldBuf[SET_REFORMER_H_WARN1]		= Fault_Cfg.set_reformer_h_warn1  ; // 重整器超温1级告警定值
    usSRegHoldBuf[TIME_REFORMER_H_WARN1]	= Fault_Cfg.time_reformer_h_warn1 ; // 重整器超温1级告警时间定值
    usSRegHoldBuf[KO_REFORMER_H_WARN1]		= Fault_Cfg.ko_reformer_h_warn1   ; // 重整器超温1级告警开出
    usSRegHoldBuf[FUNC_REFORMER_H_FAULT2]	= Fault_Cfg.func_reformer_h_fault2; // 重整器超温2级故障投退
    usSRegHoldBuf[SET_REFORMER_H_FAULT2]	= Fault_Cfg.set_reformer_h_fault2 ; // 重整器超温2级故障定值
    usSRegHoldBuf[TIME_REFORMER_H_FAULT2]	= Fault_Cfg.time_reformer_h_fault2; // 重整器超温2级故障时间定值
    usSRegHoldBuf[KO_REFORMER_H_FAULT2]		= Fault_Cfg.ko_reformer_h_fault2  ; // 重整器超温2级故障开出

    usSRegHoldBuf[FUNC_REFORMER_L_WARN1]	= Fault_Cfg.func_reformer_l_warn1 ; // 重整器低温1级告警投退
    usSRegHoldBuf[SET_REFORMER_L_WARN1]		= Fault_Cfg.set_reformer_l_warn1  ; // 重整器低温1级告警定值
    usSRegHoldBuf[TIME_REFORMER_L_WARN1]	= Fault_Cfg.time_reformer_l_warn1 ; // 重整器低温1级告警时间定值
    usSRegHoldBuf[KO_REFORMER_L_WARN1]		= Fault_Cfg.ko_reformer_l_warn1   ; // 重整器低温1级告警开出
    usSRegHoldBuf[FUNC_REFORMER_L_FAULT2]	= Fault_Cfg.func_reformer_l_fault2; // 重整器低温2级故障投退
    usSRegHoldBuf[SET_REFORMER_L_FAULT2]	= Fault_Cfg.set_reformer_l_fault2 ; // 重整器低温2级故障定值
    usSRegHoldBuf[TIME_REFORMER_L_FAULT2]	= Fault_Cfg.time_reformer_l_fault2; // 重整器低温2级故障时间定值
    usSRegHoldBuf[KO_REFORMER_L_FAULT2]		= Fault_Cfg.ko_reformer_l_fault2  ; // 重整器低温2级故障开出

    usSRegHoldBuf[FUNC_INT_TANK_L_WARN1]	= Fault_Cfg.func_int_tank_l_warn1 ; // 内置水箱液位低1级告警投退
    usSRegHoldBuf[SET_INT_TANK_L_WARN1]		= Fault_Cfg.set_int_tank_l_warn1  ; // 内置水箱液位低1级告警定值
    usSRegHoldBuf[TIME_INT_TANK_L_WARN1]	= Fault_Cfg.time_int_tank_l_warn1 ; // 内置水箱液位低1级告警时间定值
    usSRegHoldBuf[KO_INT_TANK_L_WARN1]		= Fault_Cfg.ko_int_tank_l_warn1   ; // 内置水箱液位低1级告警开出
    usSRegHoldBuf[FUNC_INT_TANK_L_FAULT2]	= Fault_Cfg.func_int_tank_l_fault2; // 内置水箱液位低2级故障投退
    usSRegHoldBuf[SET_INT_TANK_L_FAULT2]	= Fault_Cfg.set_int_tank_l_fault2 ; // 内置水箱液位低2级故障定值
    usSRegHoldBuf[TIME_INT_TANK_L_FAULT2]	= Fault_Cfg.time_int_tank_l_fault2; // 内置水箱液位低2级故障时间定值
    usSRegHoldBuf[KO_INT_TANK_L_FAULT2]		= Fault_Cfg.ko_int_tank_l_fault2  ; // 内置水箱液位低2级故障开出

    usSRegHoldBuf[FUNC_PUMP_PRESSURE_WARN1]	= Fault_Cfg.func_pump_pressure_warn1 ;	// 液压高1级告警投退
    usSRegHoldBuf[SET_PUMP_PRESSURE_WARN1]	= Fault_Cfg.set_pump_pressure_warn1  ;	// 液压高1级告警定值
    usSRegHoldBuf[TIME_PUMP_PRESSURE_WARN1]	= Fault_Cfg.time_pump_pressure_warn1 ;	// 液压高1级告警时间定值
    usSRegHoldBuf[KO_PUMP_PRESSURE_WARN1]	= Fault_Cfg.ko_pump_pressure_warn1   ;  // 液压高1级告警开出
    usSRegHoldBuf[FUNC_PUMP_PRESSURE_FAULT2]= Fault_Cfg.func_pump_pressure_fault2;  // 液压高2级故障投退
    usSRegHoldBuf[SET_PUMP_PRESSURE_FAULT2]	= Fault_Cfg.set_pump_pressure_fault2 ;  // 液压高2级故障定值
    usSRegHoldBuf[TIME_PUMP_PRESSURE_FAULT2]= Fault_Cfg.time_pump_pressure_fault2;  // 液压高2级故障时间定值
    usSRegHoldBuf[KO_PUMP_PRESSURE_FAULT2]	= Fault_Cfg.ko_pump_pressure_fault2  ;  // 液压高2级故障开出

    usSRegHoldBuf[FUNC_HYDROGEN_PRESSURE_H_WARN1]	= Fault_Cfg.func_hydrogen_pressure_h_warn1 ;	// 氢气气压高1级告警投退
    usSRegHoldBuf[SET_HYDROGEN_PRESSURE_H_WARN1]	= Fault_Cfg.set_hydrogen_pressure_h_warn1  ;  	// 氢气气压高1级告警定值
    usSRegHoldBuf[TIME_HYDROGEN_PRESSURE_H_WARN1]	= Fault_Cfg.time_hydrogen_pressure_h_warn1 ; 	// 氢气气压高1级告警时间定值
    usSRegHoldBuf[KO_HYDROGEN_PRESSURE_H_WARN1]		= Fault_Cfg.ko_hydrogen_pressure_h_warn1   ;   	// 氢气气压高1级告警开出
    usSRegHoldBuf[FUNC_HYDROGEN_PRESSURE_H_FAULT2]	= Fault_Cfg.func_hydrogen_pressure_h_fault2;	// 氢气气压高2级故障投退
    usSRegHoldBuf[SET_HYDROGEN_PRESSURE_H_FAULT2]	= Fault_Cfg.set_hydrogen_pressure_h_fault2 ; 	// 氢气气压高2级故障定值
    usSRegHoldBuf[TIME_HYDROGEN_PRESSURE_H_FAULT2]	= Fault_Cfg.time_hydrogen_pressure_h_fault2;	// 氢气气压高2级故障时间定值
    usSRegHoldBuf[KO_HYDROGEN_PRESSURE_H_FAULT2]	= Fault_Cfg.ko_hydrogen_pressure_h_fault2  ;	// 氢气气压高2级故障开出

    usSRegHoldBuf[FUNC_HYDROGEN_PRESSURE_L_WARN1]	= Fault_Cfg.func_hydrogen_pressure_l_warn1 ; 	// 氢气气压低1级告警投退
    usSRegHoldBuf[SET_HYDROGEN_PRESSURE_L_WARN1]	= Fault_Cfg.set_hydrogen_pressure_l_warn1  ;  	// 氢气气压低1级告警定值
    usSRegHoldBuf[TIME_HYDROGEN_PRESSURE_L_WARN1]	= Fault_Cfg.time_hydrogen_pressure_l_warn1 ; 	// 氢气气压低1级告警时间定值
    usSRegHoldBuf[KO_HYDROGEN_PRESSURE_L_WARN1]		= Fault_Cfg.ko_hydrogen_pressure_l_warn1   ;   	// 氢气气压低1级告警开出
    usSRegHoldBuf[FUNC_HYDROGEN_PRESSURE_L_FAULT2]	= Fault_Cfg.func_hydrogen_pressure_l_fault2;	// 氢气气压低2级故障投退
    usSRegHoldBuf[SET_HYDROGEN_PRESSURE_L_FAULT2]	= Fault_Cfg.set_hydrogen_pressure_l_fault2 ; 	// 氢气气压低2级故障定值
    usSRegHoldBuf[TIME_HYDROGEN_PRESSURE_L_FAULT2]	= Fault_Cfg.time_hydrogen_pressure_l_fault2;	// 氢气气压低2级故障时间定值
    usSRegHoldBuf[KO_HYDROGEN_PRESSURE_L_FAULT2]	= Fault_Cfg.ko_hydrogen_pressure_l_fault2  ;  	// 氢气气压低2级故障开出

    usSRegHoldBuf[FUNC_ELEC_U_H_WARN1]	= Fault_Cfg.func_elec_u_h_warn1 ;			// 电堆电压高1级告警投退
    usSRegHoldBuf[SET_ELEC_U_H_WARN1]	= Fault_Cfg.set_elec_u_h_warn1  ;         	// 电堆电压高1级告警定值
    usSRegHoldBuf[TIME_ELEC_U_H_WARN1]	= Fault_Cfg.time_elec_u_h_warn1 ;        	// 电堆电压高1级告警时间定值
    usSRegHoldBuf[KO_ELEC_U_H_WARN1]	= Fault_Cfg.ko_elec_u_h_warn1   ;          	// 电堆电压高1级告警开出
    usSRegHoldBuf[FUNC_ELEC_U_H_FAULT2]	= Fault_Cfg.func_elec_u_h_fault2;       	// 电堆电压高2级故障投退
    usSRegHoldBuf[SET_ELEC_U_H_FAULT2]	= Fault_Cfg.set_elec_u_h_fault2 ;        	// 电堆电压高2级故障定值
    usSRegHoldBuf[TIME_ELEC_U_H_FAULT2]	= Fault_Cfg.time_elec_u_h_fault2;       	// 电堆电压高2级故障时间定值
    usSRegHoldBuf[KO_ELEC_U_H_FAULT2]	= Fault_Cfg.ko_elec_u_h_fault2  ;         	// 电堆电压高2级故障开出
                                          
    usSRegHoldBuf[FUNC_ELEC_U_L_WARN1]	= Fault_Cfg.func_elec_u_l_warn1 ;        	// 电堆电压低1级告警投退
    usSRegHoldBuf[SET_ELEC_U_L_WARN1]	= Fault_Cfg.set_elec_u_l_warn1  ;         	// 电堆电压低1级告警定值
    usSRegHoldBuf[TIME_ELEC_U_L_WARN1]	= Fault_Cfg.time_elec_u_l_warn1 ;        	// 电堆电压低1级告警时间定值
    usSRegHoldBuf[KO_ELEC_U_L_WARN1]	= Fault_Cfg.ko_elec_u_l_warn1   ;          	// 电堆电压低1级告警开出
    usSRegHoldBuf[FUNC_ELEC_U_L_FAULT2]	= Fault_Cfg.func_elec_u_l_fault2;       	// 电堆电压低2级故障投退
    usSRegHoldBuf[SET_ELEC_U_L_FAULT2]	= Fault_Cfg.set_elec_u_l_fault2 ;        	// 电堆电压低2级故障定值
    usSRegHoldBuf[TIME_ELEC_U_L_FAULT2]	= Fault_Cfg.time_elec_u_l_fault2;       	// 电堆电压低2级故障时间定值
    usSRegHoldBuf[KO_ELEC_U_L_FAULT2]	= Fault_Cfg.ko_elec_u_l_fault2  ;         	// 电堆电压低2级故障开出

    usSRegHoldBuf[FUNC_ELEC_TEMP1_H_WARN1]	= Fault_Cfg.func_elec_temp1_h_warn1 ;	// 电堆超温1级告警投退
    usSRegHoldBuf[SET_ELEC_TEMP1_H_WARN1]	= Fault_Cfg.set_elec_temp1_h_warn1  ;	// 电堆超温1级告警定值
    usSRegHoldBuf[TIME_ELEC_TEMP1_H_WARN1]	= Fault_Cfg.time_elec_temp1_h_warn1 ; 	// 电堆超温1级告警时间定值
    usSRegHoldBuf[KO_ELEC_TEMP1_H_WARN1]	= Fault_Cfg.ko_elec_temp1_h_warn1   ;  	// 电堆超温1级告警开出
    usSRegHoldBuf[FUNC_ELEC_TEMP1_H_FAULT2]	= Fault_Cfg.func_elec_temp1_h_fault2;   // 电堆超温2级故障投退
    usSRegHoldBuf[SET_ELEC_TEMP1_H_FAULT2]	= Fault_Cfg.set_elec_temp1_h_fault2 ; 	// 电堆超温2级故障定值
    usSRegHoldBuf[TIME_ELEC_TEMP1_H_FAULT2]	= Fault_Cfg.time_elec_temp1_h_fault2;   // 电堆超温2级故障时间定值
    usSRegHoldBuf[KO_ELEC_TEMP1_H_FAULT2]	= Fault_Cfg.ko_elec_temp1_h_fault2  ; 	// 电堆超温2级故障开出

    usSRegHoldBuf[POWER_CTRL]	= 0;                    // 产生功率
    usSRegHoldBuf[DAILY_ENERGY_CTRL]	= 0;     // 日发电量
    usSRegHoldBuf[ALL_ENERGY_CTRL]	= 0;          // 累计发电量

    usSRegHoldBuf[UART1_PROTOCOL]	    = ctu_cfg.uart_protocol;    //北向串口1通信协议
    usSRegHoldBuf[UART1_BAUD_RATE]	    = ctu_cfg.uart_baud;
    usSRegHoldBuf[UART1_BAUD_RATE__]    = ctu_cfg.uart_baud >> 16;  //北向串口1波特率
    usSRegHoldBuf[UART1_CHECK_FORMAT]	= ctu_cfg.uart_check;       //北向串口1校验格式
    usSRegHoldBuf[MODBUS_SLAVE_ADDR]	= ctu_cfg.modbus_slave_addr;//Modbus从机地址

    usSRegHoldBuf[FILE_CRC_OUT-3000]    = OTA_Get_CRC_Result();//校验结果

//    usSRegHoldBuf[PRESSURE_RELIEF_CNT]  = Sample_Vals.Burn_Temp;
    modbus_check_val();
}


void send_thread_entry(void *parameter)
{
    while(1)
    {

        GSE8620_ModBus_service();
        rt_thread_mdelay(1000);
    }
}

void set_modbus_value(enum ModBus_Parameter Type, uint16_t Value)
{
    usSRegHoldBuf[Type] = Value;
}

