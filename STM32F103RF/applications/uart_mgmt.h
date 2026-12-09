/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-21     IP155       the first version
 */
#ifndef APPLICATIONS_SRC_UART_MGMT_H_
#define APPLICATIONS_SRC_UART_MGMT_H_


/* board.h里面定义了，这里只需要部分串口，所以就再定义一遍，注意调试串口不需要添加 */
//#define USR_USING_UART1     /* 用于调试串口，由操作系统管理  */

//#define USR_USING_UART2     /*  */
//#define USR_USING_UART3     /*  */
#define USR_USING_UART4     /* 北向通信, Modbus协议 */
#define USR_USING_UART5     /* 预留串口 */
//#define USR_USING_UART6     /* 用于载波业务ModBus通信，从 */



enum
{
#if defined(USR_USING_UART1)
    UART1_NO   = 1,
#endif
#if defined(USR_USING_UART2)
    RS485_UART_NO   = 2,
#endif
#if defined(USR_USING_UART3)
    UART3_NO   = 3,
#endif
#if defined(USR_USING_UART4)
    UART4_NO   = 4,
#endif
#if defined(USR_USING_UART5)
    UART5_NO   = 5,
#endif
#if defined(USR_USING_UART6)
    UART6_NO   = 6,
#endif
};

enum
{
#if defined(USR_USING_UART1)
    UART1_DEV,
#endif
#if defined(USR_USING_UART2)
    UART2_DEV,
#endif
#if defined(USR_USING_UART3)
    UART3_DEV,
#endif
#if defined(USR_USING_UART4)
    UART4_DEV,
#endif
#if defined(USR_USING_UART5)
    UART5_DEV,
#endif
#if defined(USR_USING_UART6)
    UART6_DEV,
#endif
    UART_DEV_MAXS,
};

typedef struct
{
    uint8_t uart_data_bits;
    uint8_t uart_stop_bits;
    uint8_t uart_parity;
}uart_check;

// 协议类型
enum{
    MODBUS_PROT = 1,        // ModBus从机
    DLT645_PROT = 2,
    MODBUS_MASTER_PORT = 3, // ModBus主机
};

enum CHECK_BIT
{
    UART_CHECK_8N1 = 1,
    UART_CHECK_8O1 = 2,
    UART_CHECK_8E1 = 3,
};

typedef struct
{
    uint16_t uart_no;  //串口号
    uint16_t len;       //数据长度
}rx_msg_typedef;

#pragma pack(1) //一字节对齐
/* 消息队列结构体 */
typedef struct
{
    /* 消息队列控制块 */
    rt_mq_t mq_t;
    const char name[RT_NAME_MAX];
    uint8_t *msg_pool;
    uint8_t msg_size;
    uint8_t pool_size;
    uint8_t flag;
}user_mq_table_typedef;

#pragma pack()



extern struct rt_messagequeue uart_mb_mq;
extern struct rt_messagequeue uart_645_mq;

void uart_mgt_entry(void *parameter);

/* 根据串口号读取指定长度报文 */
void uart_read(uint16_t uart_no, uint8_t *p_buf, uint16_t len);
uint16_t rt_uart_send(uint16_t uart_no, void* buf, uint16_t len);
rt_err_t uart_mgmt_init(void);

rt_device_t uart_get_dev_by_no(uint8_t uart_no);

#endif /* APPLICATIONS_SRC_UART_MGMT_H_ */
