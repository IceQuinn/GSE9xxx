/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * 功能：
 * 1、用于系统空闲时启动按钮按下、通信启动命令下发时的逻辑扭转
 * 2、用于系统启动时收到停止按钮/停止命令时的逻辑扭转
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-08-13     IP155       the first version
 */
#include "main_func_event.h"
#include <rtdevice.h>





/* 事件控制块 */
static struct rt_event main_event;

int Main_Func_Event_Init(void)
{
    rt_err_t result;

    /* 初始化事件对象 */
    result = rt_event_init(&main_event, "event", RT_IPC_FLAG_PRIO);

    if (result != RT_EOK)
    {
        rt_kprintf("init event failed.\n");
        return -1;
    }
    return 0;
}

int32_t Main_Func_Event_Send(uint32_t SendEvent)
{
    rt_event_send(&main_event, SendEvent);
    return 0;
}

/*
 * event    : 想要等待的事件
 * event_flg: 事件AND/OR、清除标志位
 * timeout  : 超时时间
 * return   : 前31位是事件位，最高位是超时位，最高位置1表示超时或错误
 *  */
uint32_t Wait_Event(uint32_t event, uint8_t event_flg, int32_t timeout)
{
    uint32_t real_event_flg = 0;

    rt_err_t return_flg = 0;

    return_flg = rt_event_recv(&main_event, event, event_flg, timeout, (rt_uint32_t *)&real_event_flg);

    if(RT_EOK == return_flg)
    {
        // 获取到事件
        return real_event_flg;
    }
    else
    {
        // 超时或其他故障
        return EVENT_TIMEOUT;
    }

}

