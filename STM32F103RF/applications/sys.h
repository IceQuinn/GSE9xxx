/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-18     IP155       the first version
 */
#ifndef APPLICATIONS_SYS_H_
#define APPLICATIONS_SYS_H_

#include <stdint.h>

#define SWAP_HIGH_LOW_8BITS(value) (((value & 0xFF00) >> 8) | ((value & 0x00FF) << 8))
//数据类型
enum    data_type
{
    TYPE_NONE,
    TYPE_I8,
    TYPE_U8,
    TYPE_I16,
    TYPE_U16,
    TYPE_I32,
    TYPE_U32,
    TYPE_FLOAT,
};
//读写权限
enum
{
    _R,
    _W,
    _RW,
};

enum{
    POSITIVE_NUM,
    NEGATIVE_NUM,
};

typedef struct
{
    uint16_t    major_version_number;
    uint16_t    minor_version_number;
    uint16_t    revision_number;
    uint16_t    build_number;
}APP_Version;
extern const APP_Version g_app_version;

typedef struct project_date
{
    uint16_t hardware_year;     //工程编译年份
    uint16_t hardware_mon;      //工程编译月份
    uint16_t hardware_day;      //工程编译日份
}project_date;
extern project_date hardware_date;

typedef union
{
    uint16_t check_sta;
    struct
    {
        uint16_t check_para_sta     :1;     //参数校验状态
        uint16_t check_fault_sta    :1;     //定值校验状态

        uint16_t reserve            :14;    //预留
    };
}check_save_sta_typedef;
extern check_save_sta_typedef check_save_sta;

typedef struct
{
    uint8_t device_status_reboot;
    uint8_t device_status_powerdown;
    uint8_t device_status_powerup;
}DeviceStatusTypeDef;
extern DeviceStatusTypeDef DeviceStatusStruct;

typedef struct
{
    uint16_t ver;       // 版本号
    uint16_t len;       // 配置长度，从ugain_a开始到结构体结束
    uint16_t crc16b;    // 校验和（从第一个参数开始计算，len长度）
}rcd_header;

typedef struct
{
    /* 点号 */
    uint16_t modbus_idx;            //modbus序号;
    /* 原始数据 */
    const void *data_ptr;             //原始数据地址
    uint8_t  data_Type;              //数据类型

    /* 读写相关 */
    uint8_t  r_w;                   //读写标志位，支持只读、只写、读写
    int32_t  min_val;               //数据下限
    int32_t  max_val;               //数据上限
    uint32_t default_val;           //默认值
    /* 描述 */
    uint8_t  DescribeType[64];      //该类型的描述
}Data_Str;


extern char app_firmware_ver_ascll[];
extern char app_show_ver_ascll[];

void show_ctu_msg(void);

int32_t SetDataFromAddr(uint8_t DataType, const void *PAddr, int32_t val);
int32_t GetDataFromAddr(uint8_t DataType, const uint32_t *PAddr);
uint8_t GetDataByteFromType(uint8_t DataType);

void show_arr(char* name, void* data, int len);

void set_bit_at_address(void* addr, unsigned int n, int bit);
int get_bit_at_address(void* addr, unsigned int n);

#endif /* APPLICATIONS_SYS_H_ */
