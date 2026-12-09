/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-17     IP155       the first version
 */
#include <stdbool.h>

#include <drv_common.h>

#define DBG_TAG "ctu_cfg"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>

#include "ctu_cfg.h"
#include "crc16.h"
#include "sys.h"
#include "user_modbus.h"
#include "modbus_deal.h"
#include "user_common.h"
#include "event_deal.h"
#include "AB_check.h"
#include "user_ex_flash_mgmt.h"
#include "user_flash.h"
#include "Pump_Ctrl.h"

#define func_ctu_read       flash_read
#define func_ctu_write      flash_write

rcd_header ctu_head;                //摘要
// 本地全局变量
struct ENGINE_Cfg ctu_cfg;


void ctu_cfg_reset(void)
{
    ctu_cfg.Pump_Speed          = 10;   // 水泵控速
    ctu_cfg.Oxygen_Fan_Speed    = 60;   // 制氧风机速度
    ctu_cfg.Elec_Fan_Speed      = 20;   // 离心风机速度

    ctu_cfg.WHN_Mode            = 0;    // 燃气热水器模式 0：手动模式，1：自动模式
    ctu_cfg.WHN_Cold_Start_Temp = 5000; // 水箱温度低启动位
    ctu_cfg.WHN_Cold_Stop_Temp  = 6000; // 水箱温度高停止位

    ctu_cfg.uart_protocol   = 1;    // 串口通信协议,1=modbus协议,2=dlt645协议，3=modbus主机协议
    ctu_cfg.uart_baud       = 9600;
    ctu_cfg.uart_check      = 1;    // 串口校验格式：1=8,N,1; 2=8,O,1 3=8,E,1
    ctu_cfg.modbus_slave_addr   = 1;// 从机地址

    LOG_D("reset ctu cfg success\n");

}

void Show_Ctu_Cfg(void)
{
    rt_kprintf("CTU CFG SHOW\n");
    rt_kprintf("Pump_Speed          = %d\n", ctu_cfg.Pump_Speed);
    rt_kprintf("Oxygen_Fan_Speed    = %d\n", ctu_cfg.Oxygen_Fan_Speed);
    rt_kprintf("Elec_Fan_Speed      = %d\n", ctu_cfg.Elec_Fan_Speed);

    rt_kprintf("WHN_Mode            = %d\n", ctu_cfg.WHN_Mode);
    rt_kprintf("WHN_Cold_Start_Temp = %d\n", ctu_cfg.WHN_Cold_Start_Temp);
    rt_kprintf("WHN_Cold_Stop_Temp  = %d\n", ctu_cfg.WHN_Cold_Stop_Temp);

    rt_kprintf("uart_protocol       = %d\n", ctu_cfg.uart_protocol);
    rt_kprintf("uart_baud           = %d\n", ctu_cfg.uart_baud);
    rt_kprintf("modbus_slave_addr   = %d\n", ctu_cfg.modbus_slave_addr);
}

void ctu_cfg_save(void)
{
    AB_save(func_ctu_write, CTUCFG_ADDR_A, CTUCFG_ADDR_B, &ctu_cfg, CTU_CFG_VER, sizeof(ctu_cfg), "FLASH:CTU CFG ");
}
MSH_CMD_EXPORT(ctu_cfg_save, ctu_cfg_save);

//恢复默认值并保存
void ctu_cfg_set_default(void)
{
    ctu_cfg_reset();
    ctu_cfg_save();
    Show_Ctu_Cfg();
    post_cache_event(ETP_VALUE_RESET, SET, RT_NULL);
}
MSH_CMD_EXPORT(ctu_cfg_set_default, ctu_cfg_set_default);


void ctu_cfg_init(void)
{
    RT_ASSERT( sizeof(ctu_cfg) < CTU_MAX );

    int check_sta = 0;
    check_sta = AB_check(func_ctu_read,     //读接口
                func_ctu_write,             //写接口
                CTUCFG_ADDR_A,              //A区地址
                CTUCFG_ADDR_B,              //B区地址
                &ctu_cfg,                   //数据内存
                sizeof(ctu_cfg),            //数据大小
                "EEPROM:CTU CFG ");         //描述

    if(0 == check_sta)
    {
        //执行参数升级功能
        Show_Ctu_Cfg();
    }
    else
    {
        check_save_sta.check_para_sta = 1;
        post_cache_event(ETP_PARA_CHECK_ERROR, SET, RT_NULL);
        rt_memset(&ctu_cfg, 0, sizeof(ctu_cfg));
        ctu_cfg_set_default();

    }
}

//参数数据中心
const Data_Str ctu_cfg_date[] =
{
//通讯参数
{UART1_PROTOCOL,                        &ctu_cfg.uart_protocol,                         TYPE_U8,    _R,  0,         1,      0,      "uart1 protocol"},
{UART1_BAUD_RATE,                       &ctu_cfg.uart_baud,                             TYPE_U32,   _RW, 1200,      115200, 9600,   "uart1 baud"    },
{UART1_CHECK_FORMAT,                    &ctu_cfg.uart_check,                            TYPE_U8,    _RW, 1,         3,      1,      "uart1_check"   },
{MODBUS_SLAVE_ADDR,                     &ctu_cfg.modbus_slave_addr,                     TYPE_U8,    _RW, 1,         247,    1,      "mb_slave_addr" },

};

struct baud_byte
{
    uint32_t baud;      //波特率
    uint8_t  byte;      //控制字
};
struct baud_byte baud_byte_table[] =
{
        {1200, 0x04}, {2400, 0x08}, {4800, 0x10}, {9600, 0x20}, {115200, 0x80},
};

uint8_t baud_2_byte(uint32_t baud)
{
    uint8_t byte = -1;
    for(uint8_t i=0; i<countof(baud_byte_table); ++i)
    {
        if(baud == baud_byte_table[i].baud)
        {
            byte = baud_byte_table[i].byte;
        }
    }
    return byte;
}

uint32_t byte_2_baud(uint8_t byte)
{
    uint32_t baud = -1;
    for(uint8_t i=0; i<countof(baud_byte_table); ++i)
    {
        if(byte == baud_byte_table[i].byte)
        {
            baud = baud_byte_table[i].baud;
        }
    }
    return baud;
}

uint32_t baud_check(uint32_t baud)
{
    for(uint8_t i=0; i<countof(baud_byte_table); ++i)
    {
        if(baud == baud_byte_table[i].baud)
        {
            return baud;
        }
    }
    return 9600;
}

uint8_t ctu_cfg_search(uint16_t* ctu_idx,uint32_t addr)
{
    uint32_t i = 0;
    while(i < countof(ctu_cfg_date))
    {
        if(ctu_cfg_date[i].modbus_idx == addr)
        {
            *ctu_idx = i;
            return RT_EOK;
        }
        else
        {
            i++;
        }
    }
//    LOG_W("Find data form ctu cfg data center failed! Try again. modbus_idx=%d", addr);
    return RT_ERROR;
}

uint8_t get_ctu_cfg_modbus_size(uint8_t* byte_num,uint16_t modbus_idx)
{
    uint8_t status = 9;
    uint16_t ctu_idx = -1;
    status = ctu_cfg_search(&ctu_idx,modbus_idx);
    if(status == RT_ERROR) return RT_ERROR;
    *byte_num = GetDataByteFromType(ctu_cfg_date[ctu_idx].data_Type);
    return RT_EOK;
}


//通过点号，将数据写入参数数据中心
rt_err_t set_ctu_cfg(uint16_t modbus_idx, int32_t val)
{
    uint16_t i = 0;
    uint8_t status = 9;

    status = ctu_cfg_search(&i,modbus_idx);
    if(RT_ERROR == status) return status;

    if((ctu_cfg_date[i].r_w != _RW) && (ctu_cfg_date[i].r_w != _W))
    {
        LOG_E("The address can not write.");
        return RT_ERROR;
    }
    if((val < ctu_cfg_date[i].min_val) || (ctu_cfg_date[i].max_val < val))
    {
        val = ctu_cfg_date[i].default_val;
    }
    SetDataFromAddr(ctu_cfg_date[i].data_Type, ctu_cfg_date[i].data_ptr, val);

    ctu_cfg_save();
    return status;
}
//通过点号，从参数数据中心获取点数
rt_err_t get_ctu_cfg(uint16_t idx, int32_t *val)
{
    return RT_EOK;
}



//通过点号，获取原始数据占用字节数
uint8_t get_cfg_modbus_size(uint8_t* byte_num,uint16_t modbus_idx)
{
    uint8_t status = 9;
    status = get_ctu_cfg_modbus_size(byte_num,modbus_idx);
    if(RT_EOK == status)
        return status;
    status = get_fault_cfg_modbus_size(byte_num, modbus_idx);
    if(RT_EOK == status)
        return status;
    if((POWER_ON <= modbus_idx) && (modbus_idx < CONTROL_END))
    {
        *byte_num = 2;
        return RT_EOK;
    }
    else
        return RT_ERROR;

}

#include "user_modbus.h"
//写配置，ModBus或DLT645写数据，包括参数、定值、校准系数等
rt_err_t write_cfg(uint16_t idx, int32_t val)
{
    if((POWER_ON <= idx) && (idx < CONTROL_END))
    {
        modbus_val_set(idx, val);
        return RT_EOK;
    }
//    else if((OTA_START <= idx) && (idx < OTA_END))
//    {
//    }
    switch(idx)
    {
    default:
    {
        if(RT_EOK == set_ctu_cfg(idx, val))
        {
            return RT_EOK;
        }
    }
    }

    return RT_EOK;
}
