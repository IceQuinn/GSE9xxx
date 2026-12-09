/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-18     IP155       the first version
 */

#include "user_rtc.h"
#include <drivers/rtc.h>

//显示当前时间
void show_rtc_time(void)
{
    time_t now;
    now = time(RT_NULL);

    //struct tm   time_temp;        //RTC时间结构体

    struct tm *p_tm;



    p_tm = localtime(&now);
    //年份需要减100，月份需要加1
    rt_kprintf("today is %d %d %d %d:%d:%d\n",p_tm->tm_year-100, p_tm->tm_mon + 1, p_tm->tm_mday, p_tm->tm_hour, p_tm->tm_min, p_tm->tm_sec);

    //rt_kprintf("%s\n", ctime(&now));
}
MSH_CMD_EXPORT(show_rtc_time, show local time);

void show_local_time(void)
{
    show_rtc_time();
}

uint8_t get_month(void)
{
    time_t now;
    now = time(RT_NULL);

    struct tm *p_tm;

    p_tm = localtime(&now);
    return (uint8_t )p_tm->tm_mon + 1;
}

extern uint16_t rt_get_rtc_ms(void);

uint16_t get_rtc_ms(void)
{
    return rt_get_rtc_ms();
    return 0;
}

uint16_t set_year(uint16_t year)
{
    //获取时间
    time_t now;
    now = time(RT_NULL);
    struct tm *p_tm;
    p_tm = localtime(&now);
    //设置时间
    if(RT_EOK != set_date(year, p_tm->tm_mon+1, p_tm->tm_mday))
    {
        rt_kprintf("set RTC date failed\n");
        return 1;
    }
    return year;

}
//-100+2000，例如2021年读取读取出来的数据是121，要先减100，得出年份数，再加上2000得到实际年份
uint16_t set_month(uint16_t month)
{
    //获取时间
    time_t now;
    now = time(RT_NULL);
    struct tm *p_tm;
    p_tm = localtime(&now);
    //设置时间
    if(RT_EOK != set_date(p_tm->tm_year-100 + 2000, month, p_tm->tm_mday))
    {
        rt_kprintf("set RTC date failed\n");
        return 1;
    }
    return month;

}
uint16_t set_day(uint16_t day)
{
    //获取时间
    time_t now;
    now = time(RT_NULL);
    struct tm *p_tm;
    p_tm = localtime(&now);
    //设置时间
    if(RT_EOK != set_date(p_tm->tm_year-100+2000, p_tm->tm_mon+1, day))
    {
        rt_kprintf("set RTC date failed\n");
        return 1;
    }
    return day;
}
uint16_t set_hour(uint16_t hour)
{
    //获取时间
    time_t now;
    now = time(RT_NULL);
    struct tm *p_tm;
    p_tm = localtime(&now);
    //设置时间
    if(RT_EOK != set_time(hour, p_tm->tm_min, p_tm->tm_sec))
    {
        rt_kprintf("set RTC time failed\n");
        return 1;
    }
    return hour;

}
uint16_t set_min(uint16_t min)
{
    //获取时间
    time_t now;
    now = time(RT_NULL);
    struct tm *p_tm;
    p_tm = localtime(&now);
    //设置时间
    if(RT_EOK != set_time(p_tm->tm_hour, min, p_tm->tm_sec))
    {
        rt_kprintf("set RTC time failed\n");
        return 1;
    }
    return min;

}
uint16_t set_sec(uint16_t sec)
{
    //获取时间
    time_t now;
    now = time(RT_NULL);
    struct tm *p_tm;
    p_tm = localtime(&now);
    //设置时间
    if(RT_EOK != set_time(p_tm->tm_hour, p_tm->tm_min, sec))
    {
        rt_kprintf("set RTC time failed\n");
        return 1;
    }
    return sec;
}

//通过设置时间戳来设置时间
void set_timestamp(time_t sec)
{
    rt_device_t device;

//    sec = sec + 3600*8;

    device = rt_device_find("rtc");
    if (device == RT_NULL)
    {
        rt_kprintf("set time failed!!\n");
        return ;
    }

    /* update to RTC device. */
    rt_device_control(device, RT_DEVICE_CTRL_RTC_SET_TIME, &sec);
}

struct tm get_local_time_t(void)
{
    struct tm self_local_time;

    time_t now;
    now = time(RT_NULL);

    localtime_r(( time_t *)&now, &self_local_time);

    //rt_kprintf("%02d/%02d %02d:%02d:%02d> ", self_local_time.tm_mon+1, self_local_time.tm_mday, self_local_time.tm_hour, self_local_time.tm_min, self_local_time.tm_sec);
    return self_local_time;
}
