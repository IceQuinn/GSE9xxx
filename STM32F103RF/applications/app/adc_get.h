/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-25     IP155       the first version
 */
#ifndef APPLICATIONS_APP_ADC_GET_H_
#define APPLICATIONS_APP_ADC_GET_H_

#include <stdint.h>

/* 采集的ADC */
struct Sample_ADC_Val_Str
{
    uint16_t Ex_Tank_Temp1; // 循环水箱温度
    uint16_t Ex_Tank_Temp2; // 生活水箱温度
    uint16_t Ex_Tank_Temp3; // 燃气热水器进水口温度
    uint16_t Ex_Tank_Temp4; // 燃气热水器出水口温度

    uint16_t Int_tank_H;    // 内置水箱传感器
    uint16_t Pump_Pressure; // 泵压
    uint16_t Pump_Speed;    // 泵速
    uint16_t Burn_Temp1;    // 重整器温度传1
    uint16_t Burn_Temp2;    // 重整器温度传2
    uint16_t Burn_Temp3;    // 重整器温度传3
    uint16_t Burn_Temp4;    // 重整器温度传4

    uint16_t Air_Pressure;  // 气压

    uint16_t Elec_Temp1;    //电堆温传1
    uint16_t Elec_Temp2;    //电堆温传2

    uint16_t Elec_I;        // 电流
    uint16_t Elec_U;        // 电压

    uint16_t Reference_Vol; // 参考电压
};

extern struct Sample_ADC_Val_Str Sample_ADC_Vals;

/* ADC转换成的实际值 */
struct Sample_Val_Str
{
    int16_t  Ex_Tank_Temp1; // 循环水箱温度
    int16_t  Ex_Tank_Temp2; // 生活水箱温度
    int16_t  Ex_Tank_Temp3; // 燃气热水器进水口温度
    int16_t  Ex_Tank_Temp4; // 燃气热水器出水口温度

    int16_t  Ex_Water_In_Ttem;  //燃氢管道进水口温度
    int16_t  Ex_Water_Out_Ttem; //燃氢管道出水口温度

    uint16_t Int_tank_H;    // 内置水箱传感器
    uint16_t Pump_Pressure; // 泵压
    uint16_t Pump_Speed;    // 水泵馈速

    uint16_t  Burn_Temp1;   // 重整器温度传1
    uint16_t  Burn_Temp2;   // 重整器温度传2
    uint16_t  Burn_Temp3;   // 重整器温度传3
    uint16_t  Burn_Temp4;   // 重整器温度传4
    uint16_t  Burn_Temp;    // 重整器温度，4个温度合为1个进行判断

    uint16_t Air_Pressure;  // 气压

    int16_t  Elec_Temp1;    // 电堆温度1
    int16_t  Elec_Temp2;    // 电堆温度2
    int16_t  Elec_Temp;     // 总电堆温度

    uint16_t Elec_I;        // 电流
    uint16_t Elec_U;        // 电压

    uint16_t Reference_Vol; // 参考电压
};

extern struct Sample_Val_Str       Sample_Vals;

/* 获取重整器温度 */
int16_t Get_Burn_Temp(void);
/* 获取气压 */
int16_t Get_Air_Pressure(void);
/* 获取电堆电压 */
int16_t Get_Elec_U(void);
void adc_get_thread_entry(void* p);

#endif /* APPLICATIONS_APP_ADC_GET_H_ */
