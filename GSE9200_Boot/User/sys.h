#ifndef __SYS_H
#define __SYS_H

#include <stdint.h>

typedef struct
{
    uint16_t    major_version_number;
    uint16_t    minor_version_number;
    uint16_t    revision_number;
    uint16_t    build_number;
}APP_Version;

typedef struct project_date
{
    uint16_t hardware_year;     //工程编译年份
    uint16_t hardware_mon;      //工程编译月份
    uint16_t hardware_day;      //工程编译日份
}project_date;

void show_ctu_msg(void);
#endif
