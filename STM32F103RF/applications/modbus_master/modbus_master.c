/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-09-04     IP155       the first version
 */

#include "drv_common.h"

#include "modbus_master.h"
#include "uart_mgmt.h"
#include "sys.h"

#define MB_M_TIMEOUT    1000

rx_msg_typedef mb_m_msg = {UART4_NO};

uint16_t Int_Tank_H = 0;


/* ModBus主机通信队列 */
struct rt_messagequeue uart_mb_m_mq;
uint8_t uart_mb_m_msg_pool[64] = {0};

int8_t Modbus_Master_Init(void)
{
    rt_err_t result;

    /* 初始化消息队列 */
    result = rt_mq_init(&uart_mb_m_mq, "mb_m_mq", uart_mb_m_msg_pool, sizeof(rx_msg_typedef), sizeof(uart_mb_m_msg_pool), RT_IPC_FLAG_FIFO);
    if (result != RT_EOK)
    {
        rt_kprintf("init %s message queue failed.\n", "mb_m_mq");
        return 1;
    }
    return 0;
}

// 请求实时值
uint8_t mb_meas_tx[] = {0x01, 0x03, 0x01, 0x00, 0x00, 0x01, 0x85, 0xF6};
uint8_t mb_meas_rx[] = {0x01, 0x03, 0x02, 0x02, 0xF2, 0x38, 0xA1};

void Modbus_Master_Thread(void *parameter)
{
    uint16_t Len = 0;
    rt_err_t error = RT_EOK;
    while(1)
    {
        rt_thread_mdelay(1000);
        rt_uart_send(mb_m_msg.uart_no, mb_meas_tx, sizeof(mb_meas_tx));

        error = rt_mq_recv(&uart_mb_m_mq, &mb_m_msg, sizeof(mb_m_msg), MB_M_TIMEOUT);
        uart_read(mb_m_msg.uart_no, mb_meas_rx, mb_m_msg.len);
        if((sizeof(mb_meas_rx) == mb_m_msg.len) && (RT_EOK == error))
        {
            Len = *((uint16_t *)&mb_meas_rx[3]);
            Int_Tank_H = SWAP_HIGH_LOW_8BITS(Len);
            rt_kprintf("INT_TANK_H = %d\n", Int_Tank_H);
        }
    }
}


uint16_t Get_Int_Tank_H(void)
{
    return Int_Tank_H;
}
