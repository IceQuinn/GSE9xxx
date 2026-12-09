/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-25     IP155       the first version
 */
#ifndef APPLICATIONS_APP_MAIN_FUNC_H_
#define APPLICATIONS_APP_MAIN_FUNC_H_


/* 水氢机状态机 */
enum Hydrogen_Water_Fuel_Engine
{
    ENGINE_STA_IDLE     ,   // 空闲
    ENGINE_STA_START    ,   // 启动中
    ENGINE_STA_RUNNING  ,   // 运行中
    ENGINE_STA_CLOSING  ,   // 停止中
};

extern uint8_t engine_sta;

void Stop_Engine(void);
void main_func_thread_entry(void* p);

#endif /* APPLICATIONS_APP_MAIN_FUNC_H_ */
