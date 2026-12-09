/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-18     IP155       the first version
 */
#include <stdio.h>

#include "drv_common.h"

#define DBG_TAG "sys"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>

#include "sys.h"

const char project_name[] = "GSE9200 甲醇热水器解决方案";

const APP_Version g_app_version = {1, 0, 0, 21};    //软件版本--厂家真实版本
const APP_Version g_show_app_ver = {1, 0, 0, 1};    //软件版本--厂家对外版本
char app_firmware_ver_ascll[32] = {0};              //固件版本号以及更新日期
char app_show_ver_ascll[32] = {0};                  //软件版本号已经更新日期
project_date hardware_date;

check_save_sta_typedef check_save_sta = {0};

DeviceStatusTypeDef DeviceStatusStruct;


void printf_project_name(void)
{
    LOG_D("DEVICE NAME:   %s", project_name);
}

void check_compile_time(void)
{
    char month_list[12][5] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    char month[5];
    sscanf( __DATE__, "%s %d %d", month, (int *)&hardware_date.hardware_day, (int *)&hardware_date.hardware_year );

    uint8_t i = 0;
    for( i=0; i<12; i++)
    {
        if(0 == rt_strcmp(month, &month_list[i][0]))
        {
            hardware_date.hardware_mon = i+1;
            break;
        }
    }
    if(12 == i)
    {
        LOG_D("match month failed!!");
    }
    else
    {
        LOG_D("COMPILED DATE: %s at %s", __DATE__, __TIME__);
    }

}

void show_ctu_msg(void)
{
     /* 打印装置名称 */
    printf_project_name();

    /* 打印编译时间 */
    check_compile_time();

    /* 打印固件版本(真实版本) */
    rt_sprintf(app_firmware_ver_ascll, "%d.%d.%d.%d",
                g_app_version.major_version_number,
                g_app_version.minor_version_number,
                g_app_version.revision_number,
                g_app_version.build_number);
    LOG_D("FIRMWARE VER:  %s", app_firmware_ver_ascll);
    rt_sprintf(app_firmware_ver_ascll, "%s %02d%02d%02d",
                app_firmware_ver_ascll,
                hardware_date.hardware_year-2000,
                hardware_date.hardware_mon,
                hardware_date.hardware_day);

    /* 打印软件版本(对外公布版本) */
    rt_sprintf((char *)app_show_ver_ascll, "%d.%d.%d.%d",
            g_show_app_ver.major_version_number,
            g_show_app_ver.minor_version_number,
            g_show_app_ver.revision_number,
            g_show_app_ver.build_number);
    LOG_D("SOFT VER:      %s\n", app_show_ver_ascll);
    rt_sprintf((char *)app_show_ver_ascll, "%s %02d%02d%02d", app_show_ver_ascll, 22, 10, 1);
}
MSH_CMD_EXPORT(show_ctu_msg, show_ctu_msg);


int32_t SetDataFromAddr(uint8_t DataType, const void *PAddr, int32_t val)
{
    switch(DataType)
    {
    case TYPE_I8:
        *((int8_t *)PAddr) = val;
        break;
    case TYPE_U8:
        *((uint8_t *)PAddr) = val;
        break;
    case TYPE_I16:
        *((int16_t *)PAddr) = val;
        break;
    case TYPE_U16:
        *((uint16_t *)PAddr) = val;
        break;
    case TYPE_I32:
        *((int32_t *)PAddr) = val;
        break;
    case TYPE_U32:
        *((uint32_t *)PAddr) = val;
        break;
    case TYPE_FLOAT:
        *((float *)PAddr) = *((float *)&val);
        break;
    default:
        LOG_E("Error DataType");
        break;
    }
    return RT_EOK;
}

int32_t GetDataFromAddr(uint8_t DataType, const uint32_t *PAddr)
{
    int32_t Val = 0;
    switch(DataType)
    {
    case TYPE_I8:
        Val = (int32_t )*((int8_t *)PAddr);
        break;
    case TYPE_U8:
        Val = (int32_t )*((uint8_t *)PAddr);
        break;
    case TYPE_I16:
        Val = (int32_t )*((int16_t *)PAddr);
        break;
    case TYPE_U16:
        Val = (int32_t )*((uint16_t *)PAddr);
        break;
    case TYPE_I32:
        Val = (int32_t )*((int32_t *)PAddr);
        break;
    case TYPE_U32:
        Val = (int32_t )*((uint32_t *)PAddr);
        break;
    case TYPE_FLOAT:
        Val = (int32_t )*((float *)PAddr);
        break;
    default:
        LOG_E("Error DataType");
        break;
    }
    return Val;
}

uint8_t GetDataByteFromType(uint8_t DataType)
{
    uint8_t data_byte = -1;
    switch(DataType)
    {
    case TYPE_I8:
    case TYPE_U8:
        data_byte = 1;
        break;
    case TYPE_I16:
    case TYPE_U16:
        data_byte = 2;
        break;
    case TYPE_I32:
    case TYPE_U32:
    case TYPE_FLOAT:
        data_byte = 4;
        break;
    default :
        LOG_E("Error DataType");
        break;
    }
    return data_byte;
}

void show_arr(char* name, void* data, int len)
{
    char * ptr = (char *)data;
    rt_kprintf("%s[%d] = 0x", name, len);
    for(int i=0; i<len; i++)
        rt_kprintf("%02x", ptr[i]);
    rt_kprintf("\n");

    return;
}

void set_bit_at_address(void* addr, unsigned int n, int bit)
{
    unsigned char* byte = (unsigned char*) addr + (n / 8); // 计算字节偏移量
    unsigned int bit_position = n % 8; // 计算位在字节中的位置

    if (bit) {
        *byte |= (1 << bit_position); // 将第 bit_position 位设置为1
    } else {
        *byte &= ~(1 << bit_position); // 将第 bit_position 位设置为0
    }
}

int get_bit_at_address(void* addr, unsigned int n)
{
    unsigned char* byte = (unsigned char*) addr + (n / 8); // 计算字节偏移量
    unsigned int bit_position = n % 8; // 计算位在字节中的位置

    return (*byte & (1 << bit_position)) ? 1 : 0; // 返回该位的值
}
