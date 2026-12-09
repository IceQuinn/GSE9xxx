/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-08-13     IP155       the first version
 */
#ifndef APPLICATIONS_APP_MAIN_FUNC_EVENT_H_
#define APPLICATIONS_APP_MAIN_FUNC_EVENT_H_

#include <drv_common.h>

#define EVENT_STARTUP       (1<<0)  //启动事件
#define EVENT_STOP          (1<<1)  //停止事件

#define EVENT_TIMEOUT       (1<<31)  //停止事件

int Main_Func_Event_Init(void);

/* 发送事件 */
int32_t Main_Func_Event_Send(uint32_t SendEvent);
/* 等待事件 */
uint32_t Wait_Event(uint32_t event, uint8_t event_flg, int32_t timeout);

#endif /* APPLICATIONS_APP_MAIN_FUNC_EVENT_H_ */
