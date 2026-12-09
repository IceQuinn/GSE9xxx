/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-08     IP155       the first version
 */
#ifndef APPLICATIONS_DRV_DRV_AIP74HC_H_
#define APPLICATIONS_DRV_DRV_AIP74HC_H_

#include <drv_common.h>

struct AiP74H_Bit
{
    union{
        uint8_t Data_Bit;
        struct{
            uint8_t ReservedINCtr1  :1;
            uint8_t KI_02           :1;
            uint8_t KI_01           :1;
            uint8_t ReservedINCtr2  :1;
            uint8_t KI_Q_01         :1;
            uint8_t KI_Q_02         :1;
            uint8_t KI_Q_03         :1;
            uint8_t KI_Q_04         :1;
        };
    };
};

void AiP74HC_Thread_Entry(void *p);

enum
{
    EX_TANK_HIGH,
    EX_TANK_LOW,
    EX_TANK_MED,    // 暂时不用

};

enum
{
    EX_TANK_NO1,    // 循环水箱
    EX_TANK_NO2,    // 生活水箱
};

// 获取启动按钮状态
uint8_t Start_Btn_Get(void);
// 获取停止按钮状态
uint8_t Stop_Btn_Get(void);
// 外置水箱水位获取
uint8_t Ex_Tank_Level_Get(uint8_t No);

#endif /* APPLICATIONS_DRV_DRV_AIP74HC_H_ */
