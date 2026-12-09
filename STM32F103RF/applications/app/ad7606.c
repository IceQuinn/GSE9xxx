/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-01     IP155       the first version
 */
#include "ad7606.h"
#include <rtdevice.h>
#include <drv_common.h>
#include "user_spi.h"
#include "adc_get.h"
#include "sys.h"

#define ADC_CONVST      GET_PIN(A, 1)
#define ADC_RST         GET_PIN(C, 1)

#define ADC_CS          GET_PIN(A, 8)
#define AD7606_CS_H()   rt_pin_write(ADC_CS, PIN_HIGH)
#define AD7606_CS_L()   rt_pin_write(ADC_CS, PIN_LOW)

#define ADC_BUSY        GET_PIN(C, 13)

//-----------------------------------------------------------------------------------------片选
void AD7606_CS_Init(void)
{
    rt_pin_mode(ADC_CS, PIN_MODE_OUTPUT);
    AD7606_CS_H();
}



#define PWM_DEV_NAME        "pwm2"  /* PWM设备名称 */
#define PWM_DEV_CHANNEL     2       /* PWM通道 */

struct rt_device_pwm *pwm_dev;      /* PWM设备句柄 */

void ADC_CONVST_PWM_Init(void)
{
    rt_uint32_t period, pulse;

    period = 10000000;    /* 周期为10ms，单位为纳秒ns */
    pulse = 5000000;          /* PWM脉冲宽度值，单位为纳秒ns */

    /* 查找设备 */
    pwm_dev = (struct rt_device_pwm *)rt_device_find(PWM_DEV_NAME);
    if (pwm_dev == RT_NULL)
    {
        rt_kprintf("pwm sample run failed! can't find %s device!\n", PWM_DEV_NAME);
        return ;
    }

    /* 设置PWM周期和脉冲宽度默认值 */
    rt_pwm_set(pwm_dev, PWM_DEV_CHANNEL, period, pulse);
    /* 使能设备 */
    rt_pwm_enable(pwm_dev, PWM_DEV_CHANNEL);

    /* 设置PWM周期和脉冲宽度 */
    rt_pwm_set(pwm_dev, PWM_DEV_CHANNEL, period, pulse);
}

uint16_t AD7606_Temp_ADC[8] = {0};
void ADC_BUSY_IRQ_CB(void)
{
    AD7606_CS_L();
    HAL_SPI_Receive_DMA(&hspi1, (uint8_t *)AD7606_Temp_ADC, sizeof(AD7606_Temp_ADC));
//    HAL_SPI_Transmit_DMA(&hspi1, (uint8_t *)AD7606_Temp_ADC, sizeof(AD7606_Temp_ADC));
//    HAL_SPI_Transmit(&hspi1, (uint8_t *)AD7606_Temp_ADC, sizeof(AD7606_Temp_ADC), 1000);
}
MSH_CMD_EXPORT(ADC_BUSY_IRQ_CB, ADC_BUSY_IRQ_CB);
void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if(hspi == &hspi1)
    {
        Sample_ADC_Vals.Air_Pressure    = SWAP_HIGH_LOW_8BITS(AD7606_Temp_ADC[0]);
        Sample_ADC_Vals.Pump_Pressure   = SWAP_HIGH_LOW_8BITS(AD7606_Temp_ADC[1]);
        Sample_ADC_Vals.Int_tank_H      = SWAP_HIGH_LOW_8BITS(AD7606_Temp_ADC[2]);
        Sample_ADC_Vals.Elec_U          = SWAP_HIGH_LOW_8BITS(AD7606_Temp_ADC[3]);
        Sample_ADC_Vals.Elec_Temp1      = SWAP_HIGH_LOW_8BITS(AD7606_Temp_ADC[4]);
        Sample_ADC_Vals.Elec_Temp2      = SWAP_HIGH_LOW_8BITS(AD7606_Temp_ADC[5]);
        Sample_ADC_Vals.Elec_I          = SWAP_HIGH_LOW_8BITS(AD7606_Temp_ADC[6]);
        Sample_ADC_Vals.Reference_Vol   = SWAP_HIGH_LOW_8BITS(AD7606_Temp_ADC[7]);
    }
    AD7606_CS_H();
}

void AD7606_BUSY_Init(void)
{
    rt_pin_mode(ADC_BUSY, PIN_MODE_INPUT_PULLUP);
    /* 绑定中断，下降沿模式，回调函数名为zero_detect_callback */
    rt_pin_attach_irq(ADC_BUSY, PIN_IRQ_MODE_FALLING, (void*)ADC_BUSY_IRQ_CB, RT_NULL);
    /* 使能中断 */
    rt_pin_irq_enable(ADC_BUSY, PIN_IRQ_ENABLE);
}

void ADC_RST_Init(void)
{
    rt_pin_mode(ADC_RST, PIN_MODE_OUTPUT);
}

void AD_RST_Reset(void)
{
    rt_pin_write(ADC_RST, PIN_HIGH);
    rt_thread_mdelay(1);
    rt_pin_write(ADC_RST, PIN_LOW);
}

void AD7606_Init(void)
{
    // 片选引脚初始化
    AD7606_CS_Init();
    // 更新中段
    AD7606_BUSY_Init();
//    rt_pin_mode(ADC_BUSY, PIN_MODE_OUTPUT);
//    rt_pin_write(ADC_BUSY, PIN_LOW);
//    rt_pin_write(ADC_BUSY, PIN_HIGH);
    // AD7606复位
    ADC_RST_Init();
    AD_RST_Reset();
    // ADC_CONVST引脚配置成PWM
    ADC_CONVST_PWM_Init();
}
