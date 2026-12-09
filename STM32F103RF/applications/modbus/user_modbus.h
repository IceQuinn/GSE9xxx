/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-21     IP155       the first version
 */
#ifndef APPLICATIONS_MODBUS_USER_MODBUS_H_
#define APPLICATIONS_MODBUS_USER_MODBUS_H_

//点表宏，业务上需要修改点表时，可修改此处值
enum ModBus_Sector{
    ANALOG          = 0,    // 模拟量
    SIGNAL          = 75,   // 信号量
    CONTROL         = 100,  // 控制量
    VALUE           = 150,  // 定值
    EVENT           = 300,  EVENT_END   = 1000,  // 事件记录
    OTA_START       = 4000, OTA_END     = 4150, // 远程升级

    MODBUS_MAX      = OTA_END,


};


enum ModBus_Parameter{
    // 模拟量
    EX_TANK_UP_H = ANALOG,  // 循环水箱
    EX_TANK_DOWN_H,         // 生活水箱
    EX_TANK_UP_TEMP1,       // 循环水箱温度
    EX_TANK_UP_TEMP2,       // 循环水箱温度
    EX_TANK_DOWN_TEMP1,     // 生活水箱温度
    EX_TANK_DOWN_TEMP2,     // 生活水箱温度
    EX_WATER_INLET_TEMP,    // 燃氢进水口温度
    EX_WATER_OUTLET_TEMP,   // 燃氢出水口温度

    INT_TANK_H,             // 甲醇水箱液位
    PUMP_PWR,               // 甲醇泵电源状态
    PUMP_CTRL_SPEED,        // 甲醇泵控制速度
    PUMP_FEEDBACK_SPEED,    // 甲醇泵反馈速度
    PUMP_PRESSURE,          // 甲醇管道压力
    COLD_SV_STA,            // 冷加热电磁阀状态
    REFORMER_SV_STA,        // 重整器电磁阀状态
    FIRE_STA,               // 点火器状态
    FIRE_MODE,              // 点火器工作模式
    OXYGEN_FAN_PWR,         // 制氧风扇电源
    OXYGEN_FAN_CTRL_SPEED,  // 制氧风扇控制速度
    OXYGEN_FAN_FEEDBACK_SPEED,  // 制氧风扇反馈速度
    REFORMER_TEMP1,         // 重整器温度1
    REFORMER_TEMP2,         // 重整器温度2
    REFORMER_TEMP3,         // 重整器温度3
    REFORMER_TEMP4,         // 重整器温度4
    REFORMER_TEMP,          // 总重整器温度，4路和为1路
    HYDROGEN_PRESSURE,      // 氢气气压
    AIR_OUTLET_STA,         // 出气电磁阀状态
    AIR_INLET_STA,          // 进气电磁阀状态
    AIR_ELEC_OUTLET_STA,    // 泄压电磁阀状态
    AIR_ELEC_OUTLET_CNT,    // 泄压次数
    AIR_ELEC_AMPERE_STA,    // 安培秒电磁阀状态
    AIR_ELEC_AMPERE_MODE,   // 安培秒电磁阀模式
    ELEC_TEMP1,             // 电堆温度1
    ELEC_TEMP2,             // 电堆温度2
    ELEC_TEMP,              // 总电堆温度
    PILE_PWR,               // 离心风机电源
    PILE_CTRL_SPEED,        // 离心风机控制速度
    PILE_FEEDBACK_SPEED,    // 离心风机反馈速度
    ELEC_U,                 // 电堆电压
    ELEC_I,                 // 电堆电流
    ELEC_POWER,             // 电堆功率
    DC_OUT,                 // 直流接触器
    DAILY_ENERGY, DAILY_ENERGY__, // 日发电量
    ALL_ENERGY,   ALL_ENERGY__,   // 累计发电量
    TIME,   TIME__,         // 运行时间
    YEAR,                   // 年
    MONTH,                  // 月
    DAY,                    // 日
    HOUR,                   // 时
    MIN,                    // 分
    SEC,                    // 秒
    CH3OH_USED, CH3OH_USED__,// 甲醇总消耗量
    WHN_MODE,               // 热水器模式控制
    WHN_PWR_CTRL,           // 热水器启动/停止
    WHN_WATER_PWR_CTRL,     // 热水器水泵开关，目前关联到了开出2上
    CH3OH_PWR_CTRL,         // 热水器甲醇泵电源控制
    CH3OH_SPEED_CTRL,       // 热水器甲醇泵速度控制
    CH3OH_FEEDBACK_SPEED,   // 热水器甲醇泵反馈速度
    WHN_START_TEMP1_SET,    //启动加热温度定值
    WHN_STOPT_TEMP1_SET,    //停止加热温度定值
    WATER_HEATER_DO_STA,    // 热水器加热状态
    WATER_HEATER_DO_FAILED, // 点火失败
    APP_VER,                // APP版本号
    START_PUMP_RATE,        // 启动时甲醇泵泵控
    START_PUMP_WAIT,        // 打开甲醇泵后等多久开启水泵
    CH3OH_USED_MIN,         //  每分钟甲醇使用量，单位g
    CH3OH_USED_TIME,    CH3OH_USED_TIME__,        // 甲醇泵使用时间
    WHN_AUTO_FIRE_FALIED_FLG,   // 自动模式下自动点火失败
    WHN_AUTO_FIRE_FALIED_FLG_RST,   // 自动模式下点火失败复位
    //

    // 信号量
    SIGNAL_BITS1 = SIGNAL,  // 信号量字节1
    SIGNAL_BITS2,           // 信号量字节2
    SIGNAL_BITS3,           // 信号量字节3
    SIGNAL_BITS4,           // 信号量字节4，系统状态
    SIGNAL_BITS5,           // 信号量字节5，开入开出

    // 控制量
    POWER_ON = CONTROL,		// 运行
    POWER_OFF,				// 停止
    POWER_STOP,				// 紧急停止
    PUMP_PWR_CTRL,		    // 水泵电源控制
    PUMP_SPEED_CTRL,        // 水泵速度控制
    COLD_SV,                // 冷加热电磁阀
    REFORMER_SV,            // 重整器电磁阀
//    FIRE_CTRL,              // 点火器
    FIRE_MODE_CTRL,         // 点火器工作模式控制
    OXYGEN_FAN_CTRL,        // 制氧风电源控制
    OXYGEN_FAN_SPEED,       // 制氧风扇速度控制
    AIR_OUTLET_CTRL,        // 出气电磁阀控制
    AIR_INLET_CTRL,         // 进气电磁阀控制
    AIR_ELEC_OUTLET_CTRL,   // 泄压电磁阀控制
    AIR_ELEC_AMPERE_CTRL,   // 安培秒电磁阀控制
    ELEC_FAN_CTRL,          // 离心风机控制
    PILE_FAN_SPEED,         // 离心风机速度
    DC_OUT_CTRL,            // 直流接触器
    KO1,                    // 开出1
    KO2,                    // 开出2
    KO3,                    // 开出3
    KO4,                    // 开出4
    KO5,                    // 开出5
    KO6,                    // 开出6
    KO7,                    // 开出7
    KO8,                    // 开出8
    KO9,                    // 开出9
    KO10,                   // 开出10
    KO11,                   // 开出11
    KO12,                   // 开出12
    KO13,                   // 开出13
    KO14,                   // 开出14
    KO15,                   // 开出15
    KO16,                   // 开出16


    CONTROL_END,

    // 定值
    FUNC_REFORMER_H_WARN1 = VALUE,  // 重整器超温1级告警投退
    SET_REFORMER_H_WARN1,   // 重整器超温1级告警定值
    TIME_REFORMER_H_WARN1,  // 重整器超温1级告警时间定值
    KO_REFORMER_H_WARN1,    // 重整器超温1级告警开出
    FUNC_REFORMER_H_FAULT2, // 重整器超温2级故障投退
    SET_REFORMER_H_FAULT2,  // 重整器超温2级故障定值
    TIME_REFORMER_H_FAULT2, // 重整器超温2级故障时间定值
    KO_REFORMER_H_FAULT2,   // 重整器超温2级故障开出

    FUNC_REFORMER_L_WARN1,  // 重整器低温1级告警投退
    SET_REFORMER_L_WARN1,   // 重整器低温1级告警定值
    TIME_REFORMER_L_WARN1,  // 重整器低温1级告警时间定值
    KO_REFORMER_L_WARN1,    // 重整器低温1级告警开出
    FUNC_REFORMER_L_FAULT2, // 重整器低温2级故障投退
    SET_REFORMER_L_FAULT2,  // 重整器低温2级故障定值
    TIME_REFORMER_L_FAULT2, // 重整器低温2级故障时间定值
    KO_REFORMER_L_FAULT2,   // 重整器低温2级故障开出

    FUNC_INT_TANK_L_WARN1,  // 内置水箱液位低1级告警投退
    SET_INT_TANK_L_WARN1,   // 内置水箱液位低1级告警定值
    TIME_INT_TANK_L_WARN1,  // 内置水箱液位低1级告警时间定值
    KO_INT_TANK_L_WARN1,    // 内置水箱液位低1级告警开出
    FUNC_INT_TANK_L_FAULT2, // 内置水箱液位低2级故障投退
    SET_INT_TANK_L_FAULT2,  // 内置水箱液位低2级故障定值
    TIME_INT_TANK_L_FAULT2, // 内置水箱液位低2级故障时间定值
    KO_INT_TANK_L_FAULT2,   // 内置水箱液位低2级故障开出

    FUNC_PUMP_PRESSURE_WARN1,   // 液压高1级告警投退
    SET_PUMP_PRESSURE_WARN1,    // 液压高1级告警定值
    TIME_PUMP_PRESSURE_WARN1,   // 液压高1级告警时间定值
    KO_PUMP_PRESSURE_WARN1,     // 液压高1级告警开出
    FUNC_PUMP_PRESSURE_FAULT2,  // 液压高2级故障投退
    SET_PUMP_PRESSURE_FAULT2,   // 液压高2级故障定值
    TIME_PUMP_PRESSURE_FAULT2,  // 液压高2级故障时间定值
    KO_PUMP_PRESSURE_FAULT2,    // 液压高2级故障开出

    FUNC_HYDROGEN_PRESSURE_H_WARN1, // 氢气气压高1级告警投退
    SET_HYDROGEN_PRESSURE_H_WARN1,  // 氢气气压高1级告警定值
    TIME_HYDROGEN_PRESSURE_H_WARN1, // 氢气气压高1级告警时间定值
    KO_HYDROGEN_PRESSURE_H_WARN1,   // 氢气气压高1级告警开出
    FUNC_HYDROGEN_PRESSURE_H_FAULT2,// 氢气气压高2级故障投退
    SET_HYDROGEN_PRESSURE_H_FAULT2, // 氢气气压高2级故障定值
    TIME_HYDROGEN_PRESSURE_H_FAULT2,// 氢气气压高2级故障时间定值
    KO_HYDROGEN_PRESSURE_H_FAULT2,  // 氢气气压高2级故障开出

    FUNC_HYDROGEN_PRESSURE_L_WARN1, // 氢气气压低1级告警投退
    SET_HYDROGEN_PRESSURE_L_WARN1,  // 氢气气压低1级告警定值
    TIME_HYDROGEN_PRESSURE_L_WARN1, // 氢气气压低1级告警时间定值
    KO_HYDROGEN_PRESSURE_L_WARN1,   // 氢气气压低1级告警开出
    FUNC_HYDROGEN_PRESSURE_L_FAULT2,// 氢气气压低2级故障投退
    SET_HYDROGEN_PRESSURE_L_FAULT2, // 氢气气压低2级故障定值
    TIME_HYDROGEN_PRESSURE_L_FAULT2,// 氢气气压低2级故障时间定值
    KO_HYDROGEN_PRESSURE_L_FAULT2,  // 氢气气压低2级故障开出

    FUNC_ELEC_U_H_WARN1,        // 电堆电压高1级告警投退
    SET_ELEC_U_H_WARN1,         // 电堆电压高1级告警定值
    TIME_ELEC_U_H_WARN1,        // 电堆电压高1级告警时间定值
    KO_ELEC_U_H_WARN1,          // 电堆电压高1级告警开出
    FUNC_ELEC_U_H_FAULT2,       // 电堆电压高2级故障投退
    SET_ELEC_U_H_FAULT2,        // 电堆电压高2级故障定值
    TIME_ELEC_U_H_FAULT2,       // 电堆电压高2级故障时间定值
    KO_ELEC_U_H_FAULT2,         // 电堆电压高2级故障开出

    FUNC_ELEC_U_L_WARN1,        // 电堆电压低1级告警投退
    SET_ELEC_U_L_WARN1,         // 电堆电压低1级告警定值
    TIME_ELEC_U_L_WARN1,        // 电堆电压低1级告警时间定值
    KO_ELEC_U_L_WARN1,          // 电堆电压低1级告警开出
    FUNC_ELEC_U_L_FAULT2,       // 电堆电压低2级故障投退
    SET_ELEC_U_L_FAULT2,        // 电堆电压低2级故障定值
    TIME_ELEC_U_L_FAULT2,       // 电堆电压低2级故障时间定值
    KO_ELEC_U_L_FAULT2,         // 电堆电压低2级故障开出

    FUNC_ELEC_TEMP1_H_WARN1,    // 电堆超温1级告警投退
    SET_ELEC_TEMP1_H_WARN1,     // 电堆超温1级告警定值
    TIME_ELEC_TEMP1_H_WARN1,    // 电堆超温1级告警时间定值
    KO_ELEC_TEMP1_H_WARN1,      // 电堆超温1级告警开出
    FUNC_ELEC_TEMP1_H_FAULT2,   // 电堆超温2级故障投退
    SET_ELEC_TEMP1_H_FAULT2,    // 电堆超温2级故障定值
    TIME_ELEC_TEMP1_H_FAULT2,   // 电堆超温2级故障时间定值
    KO_ELEC_TEMP1_H_FAULT2,     // 电堆超温2级故障开出

    POWER_CTRL,         POWER_CTRL__,           // 产生功率
    DAILY_ENERGY_CTRL,  DAILY_ENERGY_CTRLL__,   // 日发电量
    ALL_ENERGY_CTRL,    ALL_ENERGY_CTRL__,      // 累计发电量

    UART1_PROTOCOL,//北向串口1通信协议
    UART1_BAUD_RATE,        UART1_BAUD_RATE__,  //北向串口1波特率
    UART1_CHECK_FORMAT,                         //北向串口1校验格式
    MODBUS_SLAVE_ADDR,                          //Modbus从机地址

    // 事件记录
    EVENT_TIME = EVENT,     EVENT_TIME__,       // 事件时间
    EVENT_TYPE,                                 // 事件类型
    EVENT_STATUS,                               // 事件状态
    EVENT_ACT_VAL,                              // 事件动作值

    // 远程升级
    OTA_GSE_TYPE = OTA_START,                   // 产品代号
    UPGRADE_TYPE,                               // 升级类型
    FILE_VERSION,                               // 升级文件版本
    FILE_DIVIDE_SIZE,                           // 分片大小
    FILE_ALL_DIVIDES,                           // 总分片大小
    FILE_SIZE,      __FILE_SIZE,                // 程序总大小
    FILE_CRC,       __FILE_CRC,                 // 程序CRC
    FILE_CRC_OUT,                               // 校验结果

};


void send_thread_entry(void *parameter);

#endif /* APPLICATIONS_MODBUS_USER_MODBUS_H_ */
