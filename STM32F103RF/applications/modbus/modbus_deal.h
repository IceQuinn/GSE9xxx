/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-20     IP155       the first version
 */
#ifndef APPLICATIONS_MODBUS_MODBUS_DEAL_H_
#define APPLICATIONS_MODBUS_MODBUS_DEAL_H_

#include <stdint.h>

#include "user_modbus.h"

#define S_REG_INPUT_NREGS                         1 //RT_S_REG_INPUT_NREGS

#define S_REG_HOLDING_START_1                     0     //配置参数起始地址
#define S_REG_HOLDING_NREGS_1                     80    //个数
#define S_REG_HOLDING_START_2                     80    //数据起始地址
#define S_REG_HOLDING_NREGS_2                     420   //个数
#define S_REG_HOLDING_START_3                     600   //事件记录起始地址



#define S_REG_HOLDING_END_ADDR_1                  (S_REG_HOLDING_START_1+S_REG_HOLDING_NREGS_1)    //区块1末地址
#define S_REG_HOLDING_END_ADDR_2                  (S_REG_HOLDING_END_ADDR_1+S_REG_HOLDING_NREGS_2) //区块2末地址
//#define S_REG_HOLDING_END_ADDR_3                  (S_REG_HOLDING_END_ADDR_2+S_REG_HOLDING_NREGS_3) //区块3末地址
#define S_REG_HOLDING_NREGS_END_ADDR              (1000+150)              //(+150 是远程升级寄存器)
/* salve mode: holding register's all address */
#define          S_HD_RESERVE                     RT_S_HD_RESERVE
/* salve mode: input register's all address */
#define          S_IN_RESERVE                     RT_S_IN_RESERVE
/* salve mode: coil's all address */
#define          S_CO_RESERVE                     RT_S_CO_RESERVE
/* salve mode: discrete's all address */
#define          S_DI_RESERVE                     RT_S_DI_RESERVE

struct FMB_DGBINFO
{
    uint16_t drvuart_recv_num;          //串口接收字节数
    uint16_t drvuart_send_num;          //串口发送字节数
    uint16_t unpack_ok;             //解包正常计数
    uint16_t  addr_missmatch;       //解包正常，地址不匹配计数
    uint16_t unpack_err;            //包错误计数
    uint16_t app_func_err_num;       //功能码不支持计数
    uint16_t app_func_undefine_num;  //访问了未定义的点
    uint16_t restart_cnt;          //fmb线程重启次数
    uint16_t pollthread_cnt;     // mb_slave_poll线程状态（累加）
    uint16_t sendthread_cnt;      // send_thread_entry线程状态（累加）
    uint32_t pollthread_startup_time;    //pollthread线程启动时间
    uint32_t sendthread_startup_time;    //sendthread线程启动时间
    uint32_t last_comm_time;        //上一次通信的时间
    uint32_t packerr_time;          //包错误时时间戳
    uint32_t recv_timeout_time;     //接收锁超时时间戳
    uint32_t packerr_bytenum;       //当前包错误字节数

    uint8_t  packerr_buff[64];      //包错误时缓存
    uint32_t p_buf;
};
extern struct FMB_DGBINFO g_fmb_dbginfo;

extern uint16_t   usSRegHoldBuf[]  ;


#define MB_RTU_SIZE_MIN     4
#define MB_RTU_SIZE_MAX     256

#define MB_RTU_SIZE_CRC     2
#define MB_RTU_ADDR_OFF     0
#define MB_RTU_PDU_OFF      1

#define MB_PDU_SIZE_MAX     253 /*!< Maximum size of a PDU. */
#define MB_PDU_SIZE_MIN     1   /*!< Function Code */
#define MB_PDU_FUNC_OFF     0   /*!< Offset of function code in PDU. */
#define MB_PDU_DATA_OFF     1   /*!< Offset for response data in PDU. */

#define MB_ADDRESS_BROADCAST    ( 0 )   /*! Modbus broadcast address. */
#define MB_ADDRESS_MIN          ( 1 )   /*! Smallest possible slave address. */
#define MB_ADDRESS_MAX          ( 247 )

#define MB_FUNC_READ_HOLDING_REGISTER         (  3 )
#define MB_FUNC_WRITE_REGISTER                (  6 )
#define MB_FUNC_WRITE_MULTIPLE_REGISTERS      ( 16 )
#define MB_FUNC_ERROR                         ( 128 )

typedef enum
{
    MB_ENOERR,                  /*!< no error. */
    MB_ENOREG,                  /*!< illegal register address. */
    MB_EINVAL,                  /*!< illegal argument. */
    MB_EPORTERR,                /*!< porting layer error. */
    MB_ENORES,                  /*!< insufficient resources. */
    MB_EIO,                     /*!< I/O error. */
    MB_EILLSTATE,               /*!< protocol stack in illegal state. */
    MB_ETIMEDOUT,                /*!< timeout error occurred. */
    MB_ENOSENSE,                /*!< 无意义的数据，不回报文 */
} eMBErrorCode;

typedef enum
{
    MB_REG_READ,                /*!< Read register values and pass to protocol stack. */
    MB_REG_WRITE                /*!< Update register values. */
} eMBRegisterMode;

typedef enum
{
    MB_EX_NONE = 0x00,
    MB_EX_ILLEGAL_FUNCTION = 0x01,
    MB_EX_ILLEGAL_DATA_ADDRESS = 0x02,
    MB_EX_ILLEGAL_DATA_VALUE = 0x03,
    MB_EX_SLAVE_DEVICE_FAILURE = 0x04,
    MB_EX_ACKNOWLEDGE = 0x05,
    MB_EX_SLAVE_BUSY = 0x06,
    MB_EX_MEMORY_PARITY_ERROR = 0x08,
    MB_EX_GATEWAY_PATH_FAILED = 0x0A,
    MB_EX_GATEWAY_TGT_FAILED = 0x0B,
    MB_EX_INVALID_DATA = 0x0C
} eMBException;

typedef         eMBException( *pxMBFunctionHandler ) ( uint8_t * pucFrame, uint16_t * pusLength );

typedef struct
{
    uint8_t           ucFunctionCode;
    pxMBFunctionHandler pxHandler;
} xMBFunctionHandler;

void modbus_deal_thread(void *parameter);

#endif /* APPLICATIONS_MODBUS_MODBUS_DEAL_H_ */
