/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-17     IP155       the first version
 */
#ifndef APPLICATIONS_CTU_CFG_CTU_CFG_H_
#define APPLICATIONS_CTU_CFG_CTU_CFG_H_

#include <stdint.h>
//#include "eep_mgmt.h"
//#include "user_kiko.h"
//#include "uart_mgmt.h"
#include "sys.h"

/* --------------------------------------------------------------------------------------------配置参数 */

#define CTU_CFG_VER        1       //配置参数版本号
#pragma pack(1) //一字节对齐
/* Ver:1
 *
 *  */
struct ENGINE_Cfg
{
    rcd_header hdr;

    uint16_t Pump_Speed;         // 水泵控速
    uint8_t  Oxygen_Fan_Speed;   // 制氧启动时默认风机速度
    uint8_t  Elec_Fan_Speed;     // 离心风机速度

    uint8_t  WHN_Mode;              // 燃气热水器模式,0：自动，1：手动
    uint16_t WHN_Cold_Start_Temp;   // 水箱温度低启动位
    uint16_t WHN_Cold_Stop_Temp;    // 水箱温度高停止位

    uint8_t  uart_protocol;
    uint32_t uart_baud;
    uint8_t  uart_check;
    uint8_t  modbus_slave_addr;
};

extern struct ENGINE_Cfg ctu_cfg;

#pragma pack()

void ctu_cfg_init(void);
void ctu_cfg_save(void);

#endif /* APPLICATIONS_CTU_CFG_CTU_CFG_H_ */
