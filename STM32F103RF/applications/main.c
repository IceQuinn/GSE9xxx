/*
 * Copyright (c) 2006-2024, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-13     RT-Thread    first version
 */

#include <rtthread.h>
#include <rtdevice.h>
#include <drv_common.h>
#include "user_button.h"
#include "sys.h"
#include "user_common.h"
#include "main_func.h"
#include "adc_get.h"
#include "event_deal.h"
#include "ctu_cfg.h"
#include "uart_mgmt.h"
#include "gpio_ctrl.h"
#include "fault_cfg.h"
#include "user_flash.h"
#include "user_spi.h"
#include "ad7606.h"
#include "modbus_deal.h"
#include "fault_logic.h"
#include "drv_AiP74HC.h"
#include "Oxygen_Fan_Ctrl.h"
#include "TM74HC_Ctrl.h"
#include "Pile_Fan_Ctrl.h"
#include "Pump_Ctrl.h"
#include "Air_Pressure.h"
#include "ko.h"
#include "Fault_Rescue.h"
#include "elec_temp_mgmt.h"
#include "ota_protocol.h"
#include "Pump_Ctrl.h"
#include "modbus_master.h"
#include "water_heater_nano.h"
#include "CH3OH_pump_ctrl.h"

#define DBG_TAG "main"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>

/* 线程结构体 */
typedef struct
{
    char        *name;                                  /**< the name of thread */
    void        (*entry)(void *parameter);              /**entry the entry function of thread*/
    void        *parameter;                             /**parameter the parameter of thread enter function*/
    rt_uint32_t stack_size;                             /**stack_size the size of thread stack*/
    rt_uint8_t  priority;                               /**priority the priority of thread*/
    rt_uint32_t tick;                                   /**tick the time slice if there are same priority thread*/
}user_thread_table_typedef;

const user_thread_table_typedef user_thread_table[] = {
{"event",       event_deal_loop,            RT_NULL,    1024,   30, 10},    /* 事件记录线程 */
{"md_send",     send_thread_entry,          RT_NULL,    1024,   29, 10},    /* 转存数据线程 */
{"md_s",        modbus_deal_thread,         RT_NULL,    1024,   18, 10},    /* ModBus解析线程 */
//{"md_m",        Modbus_Master_Thread,       RT_NULL,    1024,   24, 10},    /* ModBus主机线程 */
//{"main_func",   main_func_thread_entry,     RT_NULL,    1024,  10, 10},    /* 主功能 */
{"ADC",         adc_get_thread_entry,       RT_NULL,    512,   16, 10},    /* 模拟量采集线程 */
//{"GPIO",        gpio_ctrl_thread_entry,     RT_NULL,    512,   25, 10},    /* GPIO控制 */
//{"Fault",       Fault_Logic_thread_entry,   RT_NULL,    512,   17, 10},    /* 保护逻辑 */
{"AiP74",       AiP74HC_Thread_Entry,       RT_NULL,    512,   22, 10},    /* 并转串输入采集 */
//{"rescue",      Fault_rescue_thread_entry,  RT_NULL,    512,   20, 10},    /* 故障处理线程 */
//{"elec_temp",   Elec_Temp_Mgmt_Thread,      RT_NULL,    512,   23, 10},    /* 电堆温度自动控制线程 */
{"OTA",         OTA_Protocol_Thread,        RT_NULL,    2048,  19, 10},    /* 远程升级 */
//{"pump_ctrl",   PUMP_PWM_Ctrl_Entry,        RT_NULL,    512,   24, 10},    /* 电堆温度自动控制线程 */
{"whn",         Water_Heater_Nano_Thread,   RT_NULL,    512,   24, 10},    /* 烧甲醇方案业务 */
{"whn_used",    CH3OH_Used_Thread,          RT_NULL,    1024,   25, 10},    /* 烧甲醇方案业务 */


};

void user_thread_init(void)
{
    rt_thread_t tid1 = RT_NULL;
    for(uint16_t i=0; i<countof(user_thread_table); i++)
    {
        tid1 = rt_thread_create(user_thread_table[i].name,  // 线程名称
                user_thread_table[i].entry,                 // 线程入口
                user_thread_table[i].parameter,             // 线程参数
                user_thread_table[i].stack_size,            // 线程栈大小
                user_thread_table[i].priority,              // 线程优先级
                user_thread_table[i].tick);                 // 线程时间片大小
        if (tid1 != RT_NULL)
        {
            rt_thread_startup(tid1);
        }
        else
        {
            LOG_E("%s thread create fail", user_thread_table[i].name);
        }
    }
}



int main(void)
{
    show_ctu_msg();

    rng_event_init();   // 事件缓冲区初始化

    flash_init();       // FLASH初始化

    TM74HC_Init();      // 串转并输出

    Pump_Init();        // 泵初始化, 依赖项：TM74HC_Init()

    OXYGEN_Init();      // 制氧风扇初始化

    Air_Pressure_Init();// 气压传感相关初始化

    PILE_Init();        // 离心风机初始化

    KO_GPIO_Init();     // KO初始化

    MX_SPI1_Init();     // AD7606 SPI初始化

    fault_cfg_init();   // 故障定值初始化

    ctu_cfg_init();     // 参数初始化

    Modbus_Master_Init();// ModBus主机初始化

    uart_mgmt_init();   // 串口初始化

    AD7606_Init();      // AD7606初始化

    user_thread_init();



    return RT_EOK;
}
