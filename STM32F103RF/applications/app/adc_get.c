/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-25     IP155       the first version
 */
#include <rtdevice.h>
#include <drv_common.h>
#include "TM74HC_Ctrl.h"
#include "adc_get.h"
#include "gpio_ctrl.h"


//--------------------------------------------------------------------------------------------------
#define ADC_DEV_NAME        "adc1"      /* ADC 设备名称 */
#define ADC_DEV_CHANNEL     2           /* ADC 通道 */
#define ADC_VAL_MAX         4096        /* 电压采样值满值 */
#define ADC_VOL_MAX         330         /* 电压值满值 */

#define SCAP_FLOAT_CHARGE   330         /* 直充门槛 */
#define SCAP_FULl_CHARGE    500         /* 重满值 */

rt_adc_device_t adc_dev;

rt_err_t adc_init(void)
{
    rt_err_t ret = RT_EOK;
    /* 查找设备 */
    adc_dev = (rt_adc_device_t)rt_device_find(ADC_DEV_NAME);
    if (adc_dev == RT_NULL)
    {
        rt_kprintf("adc sample run failed! can't find %s device!\n", ADC_DEV_NAME);
        return RT_ERROR;
    }

    /* 使能设备 */
    ret = rt_adc_enable(adc_dev, ADC_DEV_CHANNEL);

    return ret;
}


// 快排算法
void QuickSort(uint16_t *arr, int low, int high)
{
    if (low < high)
    {
        int i = low;
        int j = high;
        int k = arr[low];
        while (i < j)
        {
            while(i < j && arr[j] >= k)     // 从右向左找第一个小于k的数
            {
                j--;
            }

            if(i < j)
            {
                arr[i++] = arr[j];
            }

            while(i < j && arr[i] < k)      // 从左向右找第一个大于等于k的数
            {
                i++;
            }

            if(i < j)
            {
                arr[j--] = arr[i];
            }
        }

        arr[i] = k;

        // 递归调用
        QuickSort(arr, low, i - 1);     // 排序k左边
        QuickSort(arr, i + 1, high);    // 排序k右边
    }
}

#define PT100_CHANL     4
#define EX_TEMP_AVG_NUM 8
uint16_t ADC_Ex_Tank_Temp[PT100_CHANL][EX_TEMP_AVG_NUM] = {0};
uint8_t  ADC_Temp_Cnt = 0;
uint8_t  ADC_Temp_Start_Avg = 0;
void Get_Ex_Tank_Temp1(void)
{
    for(uint8_t i=0; i<PT100_CHANL; i++)
//    for(uint8_t i=1; i<2; i++)
    {
        SW_Channel_Set(i+1);
//        rt_thread_mdelay(75);
        rt_thread_mdelay(150);
        ADC_Ex_Tank_Temp[i][ADC_Temp_Cnt] = rt_adc_read(adc_dev, ADC_DEV_CHANNEL);
    }

    if(8 == (ADC_Temp_Cnt+1))
    {
        ADC_Temp_Start_Avg = 1;
    }
    ADC_Temp_Cnt = (ADC_Temp_Cnt+1)%EX_TEMP_AVG_NUM;

    if(ADC_Temp_Start_Avg)
    {
        uint16_t temp_ad_avg_table[4] = {0};
        for(uint8_t i=0; i<PT100_CHANL; i++)
        {
            uint32_t temp_ad_sum = 0;
            uint16_t temp_ad_avg = 0;

            QuickSort(&ADC_Ex_Tank_Temp[i][0], 0, EX_TEMP_AVG_NUM-1);
            // 删除一个最高AD和一个最低AD值，求平均值
            for (int j = 1; j < EX_TEMP_AVG_NUM-1; ++j)
            {
                temp_ad_sum += ADC_Ex_Tank_Temp[i][j];
            }
            temp_ad_avg = temp_ad_sum/(EX_TEMP_AVG_NUM-2);
            temp_ad_avg_table[i] = temp_ad_avg;
        }
        Sample_ADC_Vals.Ex_Tank_Temp1 = temp_ad_avg_table[0];
        Sample_ADC_Vals.Ex_Tank_Temp2 = temp_ad_avg_table[1];
        Sample_ADC_Vals.Ex_Tank_Temp3 = temp_ad_avg_table[2];
        Sample_ADC_Vals.Ex_Tank_Temp4 = temp_ad_avg_table[3];
    }
}


/* 计算各个通道的温度值 */
/* 测温范围需求：-20~85,这里为了判断PT10是否插入，将测温范围扩展至-50℃~200℃，对应温度AD值范围为1930~3629 */
#define TEMP_AD_MIN     2006        // AD值下限
#define TEMP_AD_MAX     3867        // AD值上限
#define TEMP_AD_DIFF    49.125        // 实际测试，(ADC采样端的)AD误差
#define TEMP_VOL_DIFF    0//-0.000096         // 实际采样电压的误差，单位V，实际采样电压+误差=理论采样电压
#define PULLUP_OHM      10000//10019.156   // 分压的上拉电阻大小（单位欧姆）
#define OP_AMP_VAL      55.86022    // 运放的放大倍数
#define OHM_TEMP        255.580166   /* -50℃的电阻值:80.31, 100℃的电阻值:139.每欧姆温变化的温度差2.555801,乘100倍 */
//#define VOL_3V3         3.282       // 实际的3.3V
#define VOL_3V3         3.3       // 实际的3.3V
#define LINE_OHMX100    180         // 线路电阻，1.8Ω，X100->180
int16_t Calc_Temp(uint16_t Temp_ADC)
{
    int16_t Temp_Val = 0;
    uint16_t Ohm_X100 = 0;

    Temp_ADC += TEMP_AD_DIFF;

    Ohm_X100 = (100.0 * -10000* Temp_ADC * VOL_3V3 - 40960000 * TEMP_VOL_DIFF * OP_AMP_VAL)/(Temp_ADC * VOL_3V3 + 4096 * TEMP_VOL_DIFF * OP_AMP_VAL - 4096 * VOL_3V3 * OP_AMP_VAL);
    Temp_Val = Get_PT100_Temp(Ohm_X100 - LINE_OHMX100);
//    Temp_Val = ((-10000* Temp_ADC * VOL_3V3 - 40960000 * TEMP_VOL_DIFF * OP_AMP_VAL)/(Temp_ADC * VOL_3V3 + 4096 * TEMP_VOL_DIFF * OP_AMP_VAL - 4096 * VOL_3V3 * OP_AMP_VAL) - 100)*OHM_TEMP;

    if((Temp_Val < -2000) || (12000 < Temp_Val))
    {
        return 0;
    }
    else
    {
        return Temp_Val;
    }
}

//--------------------------------------------------------------------------------------------------



struct Sample_ADC_Val_Str   Sample_ADC_Vals = {0};
struct Sample_Val_Str       Sample_Vals = {0};

/* 获取重整器温度 */
int16_t Get_Burn_Temp(void)
{
    return Sample_Vals.Burn_Temp;
}

uint16_t Calc_Burn_Temp(uint16_t Burn_Temp_ADC)
{
    if(((Burn_Temp_ADC >> 2) & 0x01) || ((Burn_Temp_ADC >> 15) & 0x01))
    {
        return 0;
    }
    else
    {
        return (Burn_Temp_ADC >> 3) * 25;
    }
}

void Set_Burn_Temp(int argc, char **argv)
{
    int16_t New_Burn_Temp = 0;
    if(argc >= 2)
    {
        New_Burn_Temp = atoi(argv[1]);
        Sample_Vals.Burn_Temp = New_Burn_Temp;
    }
}
MSH_CMD_EXPORT(Set_Burn_Temp, Set_Burn_Temp);

/* 获取气压 */
int16_t Get_Air_Pressure(void)
{
    return Sample_Vals.Air_Pressure;
}
void Set_Air_Pressure(int argc, char **argv)
{
    int16_t New_Air_Pressure = 0;
    if(argc >= 2)
    {
        New_Air_Pressure = atoi(argv[1]);
        Sample_Vals.Air_Pressure = New_Air_Pressure;
    }
}
MSH_CMD_EXPORT(Set_Air_Pressure, Set_Air_Pressure);

/* 获取电堆电压 */
int16_t Get_Elec_U(void)
{
    return Sample_Vals.Elec_U;
}
void Set_Elec_U(int argc, char **argv)
{
    int16_t New_Elec_U = 0;
    if(argc >= 2)
    {
        New_Elec_U = atoi(argv[1]);
        Sample_Vals.Elec_U = New_Elec_U;
    }
}
MSH_CMD_EXPORT(Set_Elec_U, Set_Elec_U);

uint16_t Calc_PUMP_Pressure(uint16_t ADC_Pressure)
{

    uint32_t PUMP_Elec_I = ((uint64_t)5000000*ADC_Pressure/32768)/160;   // mA
    uint16_t PUMP_Bar = 0;
    if(PUMP_Elec_I >= 4000)
    {
        PUMP_Bar = (PUMP_Elec_I - 4000)/0.64;
    }
    else
    {
        PUMP_Bar = 0;
    }
    return PUMP_Bar;
}



#define MAX6675_SCK     GET_PIN(C, 5)
#define MAX6675_SO1     GET_PIN(C, 6)
#define MAX6675_SO2     GET_PIN(C, 7)
#define MAX6675_SO3     GET_PIN(C, 8)
#define MAX6675_SO4     GET_PIN(C, 9)
uint32_t MAX6675_Table[4][2] = {
        {MAX6675_SO1, CS1},
        {MAX6675_SO2, CS2},
        {MAX6675_SO3, CS3},
        {MAX6675_SO4, CS4}};
void Burn_Temp_Init(void)
{
    rt_pin_mode(MAX6675_SCK, PIN_MODE_OUTPUT);

    rt_pin_mode(MAX6675_SO1, PIN_MODE_INPUT_PULLUP);
    rt_pin_mode(MAX6675_SO2, PIN_MODE_INPUT_PULLUP);
    rt_pin_mode(MAX6675_SO3, PIN_MODE_INPUT_PULLUP);
    rt_pin_mode(MAX6675_SO4, PIN_MODE_INPUT_PULLUP);
}



uint16_t Burn_Temp_Get(uint8_t chanl)
{
    uint16_t Data = 0;
    uint16_t Read_Bit = 0;
    uint32_t Read_Pin = 0;

    if((chanl < 1) || (4 < chanl))
    {
        rt_kprintf("Burn Temp Chanl Error\n");
        return 0;
    }

    Read_Pin = MAX6675_Table[chanl-1][0];
    User_GPIO_Set(MAX6675_Table[chanl-1][1], 0);

    for (int i = 0; i < 16; ++i)
    {
        rt_pin_write(MAX6675_SCK, PIN_HIGH);
        rt_thread_mdelay(2);
        Read_Bit = rt_pin_read(Read_Pin);
        rt_pin_write(MAX6675_SCK, PIN_LOW);
        rt_thread_mdelay(2);
        Data |= Read_Bit << (15 - i);
    }

    User_GPIO_Set(MAX6675_Table[chanl-1][1], 1);

    return Data;
}

void adc_get_thread_entry(void* p)
{
    adc_init();         // 外置4路温传，采用多路选择器，进行4路ADC读取
//    Pump_Speed_Init();  // 泵速采集，使用软定时，对水泵反馈的GPIO进行判断
    Burn_Temp_Init();   // 重整器温度采集，使用4个MAX6675芯片，分别进行读取ADC，类SPI协议
    while(1)
    {
        //---------------------------------------------------------------------------采集
        // 读取外置水箱4路温度传感器
//        Sample_ADC_Vals.Ex_Tank_Temp1 = Get_Ex_Tank_Temp(1);//rt_adc_read(adc_dev, ADC_DEV_CHANNEL);
//        Sample_ADC_Vals.Ex_Tank_Temp2 = Get_Ex_Tank_Temp(2);//rt_adc_read(adc_dev, ADC_DEV_CHANNEL);
//        Sample_ADC_Vals.Ex_Tank_Temp3 = Get_Ex_Tank_Temp(3);//rt_adc_read(adc_dev, ADC_DEV_CHANNEL);
//        Sample_ADC_Vals.Ex_Tank_Temp4 = Get_Ex_Tank_Temp(4);//rt_adc_read(adc_dev, ADC_DEV_CHANNEL);
//        Get_Ex_Tank_Temp();
        Get_Ex_Tank_Temp1();
        //读液位传感器PA0，AD7606上读取
        // 泵压,AD7606上读取
        // 水泵馈速，由软定时器判断
        // 4路热电偶
        Sample_ADC_Vals.Burn_Temp1  = Burn_Temp_Get(1);
        Sample_ADC_Vals.Burn_Temp2  = Burn_Temp_Get(2);
        Sample_ADC_Vals.Burn_Temp3  = Burn_Temp_Get(3);
        Sample_ADC_Vals.Burn_Temp4  = Burn_Temp_Get(4);
        // 气压传感器，AD7606上读取
        // 2路电堆温度传感器,AD7606上读取
        // 电流传感器,AD7606上读取
        // 电压传感器,AD7606上读取
        // 参考电压,AD7606上读取

        //---------------------------------------------------------------------------计算
        // 计算外置水箱4路温度
        Sample_Vals.Ex_Tank_Temp1   = Calc_Temp(Sample_ADC_Vals.Ex_Tank_Temp1);  // 10.0℃
        Sample_Vals.Ex_Tank_Temp2   = Calc_Temp(Sample_ADC_Vals.Ex_Tank_Temp2);  // 20.0℃
        Sample_Vals.Ex_Tank_Temp3   = Calc_Temp(Sample_ADC_Vals.Ex_Tank_Temp3);  // 30.0℃
        Sample_Vals.Ex_Tank_Temp4   = Calc_Temp(Sample_ADC_Vals.Ex_Tank_Temp4);  // 40.0℃
        // 液位传感器
        Sample_Vals.Int_tank_H      = 650;  // 65%
        // 泵压
        Sample_Vals.Pump_Pressure   = Calc_PUMP_Pressure(Sample_ADC_Vals.Pump_Pressure);   // 5.0Kg
        // 水泵馈速
        Sample_Vals.Pump_Speed      = Sample_ADC_Vals.Pump_Speed;
        // 重整器温度
        Sample_Vals.Burn_Temp1       = Calc_Burn_Temp(Sample_ADC_Vals.Burn_Temp1); // 230.0℃
        Sample_Vals.Burn_Temp2       = Calc_Burn_Temp(Sample_ADC_Vals.Burn_Temp2); // 230.0℃
        Sample_Vals.Burn_Temp3       = Calc_Burn_Temp(Sample_ADC_Vals.Burn_Temp3); // 230.0℃
        Sample_Vals.Burn_Temp4       = Calc_Burn_Temp(Sample_ADC_Vals.Burn_Temp4); // 230.0℃
        Sample_Vals.Burn_Temp        = (Sample_Vals.Burn_Temp1+Sample_Vals.Burn_Temp2)/2; // 230.0℃
        // 气压
//        Sample_Vals.Air_Pressure    = 500;  // 50KPa
        // 电堆温度
        Sample_Vals.Elec_Temp       = 300;  // 30.0℃
        // 参考电压
        Sample_Vals.Reference_Vol   = Sample_ADC_Vals.Reference_Vol*500.0/32768;
        rt_thread_mdelay(100);
    }

}


void show_adc(void)
{
    rt_kprintf("Ex_Tank_Temp1(ADC) = %d, Temp = %d.%d\n",  Sample_ADC_Vals.Ex_Tank_Temp1, Sample_Vals.Ex_Tank_Temp1/100, Sample_Vals.Ex_Tank_Temp1%100);
    rt_kprintf("Ex_Tank_Temp2(ADC) = %d, Temp = %d.%d\n",  Sample_ADC_Vals.Ex_Tank_Temp2, Sample_Vals.Ex_Tank_Temp2/100, Sample_Vals.Ex_Tank_Temp2%100);
    rt_kprintf("Ex_Tank_Temp3(ADC) = %d, Temp = %d.%d\n",  Sample_ADC_Vals.Ex_Tank_Temp3, Sample_Vals.Ex_Tank_Temp3/100, Sample_Vals.Ex_Tank_Temp3%100);
    rt_kprintf("Ex_Tank_Temp4(ADC) = %d, Temp = %d.%d\n",  Sample_ADC_Vals.Ex_Tank_Temp4, Sample_Vals.Ex_Tank_Temp4/100, Sample_Vals.Ex_Tank_Temp4%100);

    rt_kprintf("Int_tank_H(ADC)    = %d, H    = %d.%d\% (0~100) \n",  Sample_ADC_Vals.Int_tank_H, Sample_Vals.Int_tank_H/10, Sample_Vals.Int_tank_H%10);
    rt_kprintf("Pump_Pressure(ADC) = %d, Press= %d.%dkg \n",  Sample_ADC_Vals.Pump_Pressure, Sample_Vals.Pump_Pressure/1000, Sample_Vals.Pump_Pressure%1000);
    rt_kprintf("Pump_Speed         = %d\n",  Sample_ADC_Vals.Pump_Speed);
    rt_kprintf("Burn_Temp1    = %d, Temp = %d.%d\n",  Sample_ADC_Vals.Burn_Temp1, Sample_Vals.Burn_Temp1/100, Sample_Vals.Burn_Temp1%100);
    rt_kprintf("Burn_Temp2    = %d, Temp = %d.%d\n",  Sample_ADC_Vals.Burn_Temp2, Sample_Vals.Burn_Temp2/100, Sample_Vals.Burn_Temp2%100);
    rt_kprintf("Burn_Temp3    = %d, Temp = %d.%d\n",  Sample_ADC_Vals.Burn_Temp3, Sample_Vals.Burn_Temp3/100, Sample_Vals.Burn_Temp3%100);
    rt_kprintf("Burn_Temp4    = %d, Temp = %d.%d\n",  Sample_ADC_Vals.Burn_Temp4, Sample_Vals.Burn_Temp4/100, Sample_Vals.Burn_Temp4%100);
    rt_kprintf("Air_Pressure  = %d\n",  Sample_ADC_Vals.Air_Pressure);
    rt_kprintf("Elec_I        = %d\n",  Sample_ADC_Vals.Elec_I);
    rt_kprintf("Elec_U        = %d\n",  Sample_ADC_Vals.Elec_U);
    rt_kprintf("Reference_Vol(ADC) = %d, Vol = %d.%dV\n",  Sample_ADC_Vals.Reference_Vol, Sample_Vals.Reference_Vol/100, Sample_Vals.Reference_Vol%100);
}
MSH_CMD_EXPORT(show_adc, show_adc);


