/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-21     IP155       the first version
 */
#include <stdio.h>

#include <rtdevice.h>
#include "drv_common.h"

#include "user_common.h"
#include "uart_mgmt.h"
#include "ctu_cfg.h"

#define DBG_TAG "uart"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>

/* ----------------------- Static variables ---------------------------------*/
struct uart_table
{
    uint8_t uart_no;                    //串口号
    uint8_t *uart_protocol;             //协议
    rt_device_t dev;                    //串口设备
    uint16_t ctrl_pin;                  //控制引脚
    uint32_t *uart_baud;                //波特率
    uint8_t *uart_check;               //校验格式
    uint16_t oflag;                     //收发模式
};

struct uart_table uart_dev[] =
{
        {UART4_NO, &ctu_cfg.uart_protocol, RT_NULL, RT_NULL, &ctu_cfg.uart_baud, &ctu_cfg.uart_check, RT_DEVICE_FLAG_INT_RX | RT_DEVICE_FLAG_DMA_TX},
};

rt_device_t uart_get_dev_by_no(uint8_t uart_no)
{
    for (uint16_t i=0; i < countof(uart_dev); ++i)
    {
        if((uart_no == uart_dev[i].uart_no))
        {
            return uart_dev[i].uart_no;
        }
    }
    LOG_E("find uart dev failed !");
    return RT_NULL;
}

//串口3管理
static struct rt_timer uart3_time;
uint16_t uart3_len = 0;
/* 定时器 2 超时函数 */
static void u3_timeout_callback(void* parameter)
{
    for (uint16_t i=0; i < countof(uart_dev); ++i)
    {
//        if((UART3_NO == uart_dev[i].uart_no))
//        {
//            rx_msg_typedef rx_msg = {uart_dev[i].uart_no, uart3_len};
//            if(MODBUS_PROT == *uart_dev[i].uart_protocol)
//            {
//                rt_mq_send(&uart_mb_mq, &rx_msg, sizeof(rx_msg));
//            }
//            else if (DLT645_PROT == *uart_dev[i].uart_protocol)
//            {
//                rt_mq_send(&uart_645_mq, &rx_msg, sizeof(rx_msg));
//            }
//            uart3_len = 0;
//        }
    }

}
void uart3_timer_init(void)
{
    /* 初始化定时器 */
    rt_timer_init(&uart3_time, "u3_time",  /* 定时器名字是 timer1 */
                    u3_timeout_callback, /* 超时时回调的处理函数 */
                    RT_NULL, /* 超时函数的入口参数 */
                    5, /* 定时长度，以 OS Tick 为单位，即 3 个 OS Tick */
                    RT_TIMER_FLAG_ONE_SHOT); /* 周期性定时器 */
}
void uart3_timer_restart(void)
{
    rt_timer_start(&uart3_time);
}

//串口5管理
static struct rt_timer uart5_time;
uint16_t uart5_len = 0;
/* 定时器 5 超时函数 */
static void u5_timeout_callback(void* parameter)
{
    for (uint16_t i=0; i < countof(uart_dev); ++i)
    {
        if(UART4_NO == uart_dev[i].uart_no)
        {
            rx_msg_typedef rx_msg = {uart_dev[i].uart_no, uart5_len};
            if(MODBUS_PROT == *uart_dev[i].uart_protocol)
            {
                rt_mq_send(&uart_mb_mq, &rx_msg, sizeof(rx_msg));
            }
            else if (DLT645_PROT == *uart_dev[i].uart_protocol)
            {
                rt_mq_send(&uart_645_mq, &rx_msg, sizeof(rx_msg));
            }
            uart5_len = 0;
        }
    }

}
void uart5_timer_init(void)
{
    /* 初始化定时器 */
    rt_timer_init(&uart5_time, "u5_time",  /* 定时器名字是 timer1 */
                    u5_timeout_callback, /* 超时时回调的处理函数 */
                    RT_NULL, /* 超时函数的入口参数 */
                    40, /* 定时长度，以 OS Tick 为单位，即 3 个 OS Tick */
                    RT_TIMER_FLAG_ONE_SHOT); /* 周期性定时器 */
}
void uart5_timer_restart(void)
{
    rt_timer_start(&uart5_time);
}

/* 根据串口号读取指定长度报文 */
void uart_read(uint16_t uart_no, uint8_t *p_buf, uint16_t len)
{
    for (uint16_t i=0; i < countof(uart_dev); ++i)
    {
        if(uart_no == uart_dev[i].uart_no)
        {
            if(len != rt_device_read(uart_dev[i].dev, 0, p_buf, len))
            {
                rt_kprintf("get error uart buf\n");
            }
        }
    }
}

rt_err_t uart_tx_complete(rt_device_t dev)
{
    for(uint8_t i=0; i<countof(uart_dev); i++)
    {
        if(dev == uart_dev[i].dev)
        {
            if(0 != uart_dev[i].ctrl_pin)
            {
                rt_pin_write(uart_dev[i].ctrl_pin, PIN_LOW);
            }
        }
    }

    return RT_EOK;
}

uint16_t rt_uart_send(uint16_t uart_no, void* buf, uint16_t len)
{
    for(uint8_t i=0; i<countof(uart_dev); i++)
    {
        if(uart_no == uart_dev[i].uart_no)
        {
            if(0 != uart_dev[i].ctrl_pin)
            {
                rt_pin_write(uart_dev[i].ctrl_pin, PIN_HIGH);
                rt_device_write(uart_dev[i].dev, 0, buf, len);
                //如果是轮询发送的情况，则直接发送完切换为接收
                if(RT_DEVICE_FLAG_INT_RX == uart_dev[i].oflag)
                {
                    rt_pin_write(uart_dev[i].ctrl_pin, PIN_LOW);
                }
            }
            else
            {
                rt_device_write(uart_dev[i].dev, 0, buf, len);
            }

            return len;
        }
    }
    return 0;
}

static rt_err_t uart_rx_callback(rt_device_t dev, rt_size_t size)
{
    uint8_t i=0;
    for(i=0; i<UART_DEV_MAXS; i++)
    {
        if(dev == uart_dev[i].dev)
        {
//            if((UART4_NO == uart_dev[i].uart_no) && (RT_EBUSY == check_wl_mode(size)))
//            {
//                return RT_EOK;
//            }
            if(MODBUS_PROT == *uart_dev[i].uart_protocol)
            {
                if(RT_DEVICE_FLAG_INT_RX & uart_dev[i].oflag)
                {
                    uart5_len++;
                    uart5_timer_restart();
                }
                else
                {
                    rx_msg_typedef rx_msg = {uart_dev[i].uart_no, size};
                    rt_mq_send(&uart_mb_mq, &rx_msg, sizeof(rx_msg));
                }
            }
            else if (DLT645_PROT == *uart_dev[i].uart_protocol)
            {
//                if((RT_DEVICE_FLAG_INT_RX == uart_dev[i].oflag) && (UART3_NO == uart_dev[i].uart_no))
//                {
//                    uart3_len++;
//                    uart3_timer_restart();
//                }
//                else if ((RT_DEVICE_FLAG_INT_RX == uart_dev[i].oflag) && (UART5_NO == uart_dev[i].uart_no))
//                {
//                    uart5_len++;
//                    uart5_timer_restart();
//                }
//                else
//                {
                    rx_msg_typedef rx_msg = {uart_dev[i].uart_no, size};
                    rt_mq_send(&uart_645_mq, &rx_msg, sizeof(rx_msg));
//                }
            }
            else if (MODBUS_MASTER_PORT == *uart_dev[i].uart_protocol)
            {
                extern struct rt_messagequeue uart_mb_m_mq;
                rx_msg_typedef rx_msg = {uart_dev[i].uart_no, size};
                rt_mq_send(&uart_mb_m_mq, &rx_msg, sizeof(rx_msg));
            }

        }
    }
    return RT_EOK;
}

void get_uart_check(uint8_t check_bit, uart_check *p_check)
{
//    RT_ASSERT((UART_CHECK_8N1 == check_bit) || (UART_CHECK_8O1 == check_bit) || (UART_CHECK_8E1 == check_bit));
    switch(check_bit)
    {
    case UART_CHECK_8N1:
        p_check->uart_data_bits = DATA_BITS_8;
        p_check->uart_parity = PARITY_NONE;
        p_check->uart_stop_bits = STOP_BITS_1;
        break;
    case UART_CHECK_8O1:
        p_check->uart_data_bits = DATA_BITS_8;
        p_check->uart_parity = PARITY_ODD;
        p_check->uart_stop_bits = STOP_BITS_1;
        break;
    case UART_CHECK_8E1:
        p_check->uart_data_bits = DATA_BITS_9;
        p_check->uart_parity = PARITY_EVEN;
        p_check->uart_stop_bits = STOP_BITS_1;
        break;
    default:
        break;
    }
}

void uart_init(void)
{
    for(uint8_t i=0; i<countof(uart_dev); i++)
    {
        if(RT_NULL != uart_dev[i].ctrl_pin)
        {
            rt_pin_mode(uart_dev[i].ctrl_pin, PIN_MODE_OUTPUT);
            rt_pin_write(uart_dev[i].ctrl_pin, PIN_LOW);
        }
        char serial_name[RT_NAME_MAX] = {0};
        snprintf(serial_name, 7, "uart%d", uart_dev[i].uart_no);
        uart_dev[i].dev = rt_device_find(serial_name);
        if(RT_NULL != uart_dev[i].dev)
        {
            uart_check _uart_check = {0};
            get_uart_check(*uart_dev[i].uart_check, &_uart_check);
            struct serial_configure config = RT_SERIAL_CONFIG_DEFAULT;  /* 初始化配置参数 */
            config.baud_rate = *uart_dev[i].uart_baud;
            config.data_bits = _uart_check.uart_data_bits;
            config.stop_bits = _uart_check.uart_stop_bits;
            config.bufsz     = 512;
            config.parity    = _uart_check.uart_parity;

            /* step3：控制串口设备。通过控制接口传入命令控制字，与控制参数 */
            rt_device_control(uart_dev[i].dev, RT_DEVICE_CTRL_CONFIG, &config);

            /* step4：打开串口设备。以中断接收及轮询发送模式打开串口设备 */
            rt_device_open(uart_dev[i].dev, uart_dev[i].oflag);

            rt_device_set_rx_indicate(uart_dev[i].dev, uart_rx_callback);
        }
    }

//#if defined(USR_USING_UART1)
//
//#if defined(USR_USING_UART1_CTRL)
//    rt_pin_mode(UART1_CTRL_PIN, PIN_MODE_OUTPUT);
//    rt_pin_write(UART1_CTRL_PIN, PIN_LOW);
//#endif
//
//    uart_dev[UART1_NO].dev = rt_device_find(UART1_NAME);
//    if(uart_dev[UART1_NO].dev != RT_NULL)
//    {
//        uart_check _uart_check = {0};
//        get_uart_check(ctu_cfg.uart1_check, &_uart_check);
//        struct serial_configure config = RT_SERIAL_CONFIG_DEFAULT;  /* 初始化配置参数 */
//        config.baud_rate = ctu_cfg.uart1_baud;
//        config.data_bits = _uart_check.uart_data_bits;
//        config.stop_bits = _uart_check.uart_stop_bits;
//        config.bufsz     = 512;
//        config.parity    = _uart_check.uart_parity;
//
//        /* step3：控制串口设备。通过控制接口传入命令控制字，与控制参数 */
//        rt_device_control(uart_dev[UART1_NO].dev, RT_DEVICE_CTRL_CONFIG, &config);
//
//        /* step4：打开串口设备。以中断接收及轮询发送模式打开串口设备 */
//        rt_device_open(uart_dev[UART1_NO].dev, RT_DEVICE_OFLAG_RDWR | RT_DEVICE_FLAG_DMA_RX | RT_DEVICE_FLAG_DMA_TX);
//
//        rt_device_set_rx_indicate(uart_dev[UART1_NO].dev, uart_rx_callback);
////        rt_device_set_tx_complete(uart_dev[UART1_NO].dev, uart_tx_complete);
//    }

//#endif /* BSP_USING_UART1 */

}

/* ModBus通信队列 */
struct rt_messagequeue uart_mb_mq;
uint8_t uart_mb_msg_pool[64] = {0};

/* DLT645通信队列 */
struct rt_messagequeue uart_645_mq;
uint8_t uart_645_msg_pool[64] = {0};



rt_err_t user_mq_init(void)
{
    rt_err_t result;

    user_mq_table_typedef user_mq[] = {
            {&uart_mb_mq,   "mb_mq",  uart_mb_msg_pool,  sizeof(rx_msg_typedef), sizeof(uart_mb_msg_pool),  RT_IPC_FLAG_FIFO},
            {&uart_645_mq,  "645_mq", uart_645_msg_pool, sizeof(rx_msg_typedef), sizeof(uart_645_msg_pool), RT_IPC_FLAG_FIFO},
    };

    for (uint8_t i = 0; i < countof(user_mq); ++i)
    {
        /* 初始化消息队列 */
        result = rt_mq_init(user_mq[i].mq_t,
                user_mq[i].name,
                user_mq[i].msg_pool,
                user_mq[i].msg_size,
                user_mq[i].pool_size,
                user_mq[i].flag);
        if (result != RT_EOK)
        {
            rt_kprintf("init %s message queue failed.\n", user_mq[i].name);
            return RT_ERROR;
        }
    }
    return RT_EOK;
}
/* 串口初始化 */
rt_err_t uart_mgmt_init(void)
{
    uart5_timer_init();
//    uart3_timer_init();
    user_mq_init();
    uart_init();
//    wl_uart_cfg();


    return RT_EOK;
}

void uart_mgt_entry(void *parameter)
{
    wl_gpio_init();
    while(1)
    {
        wl_cfg();
        rt_thread_mdelay(100);
    }
}
