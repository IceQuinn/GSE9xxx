/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-20     IP155       the first version
 */
#include <time.h>
#include "drv_common.h"

#include "modbus_deal.h"
#include "crc16.h"
#include "ctu_cfg.h"
#include "user_common.h"
#include "uart_mgmt.h"



rx_msg_typedef rx_msg = {0};


uint8_t mb_RTU_rx_buf[MB_RTU_SIZE_MAX];
uint16_t mb_RcvBufferPos;

uint8_t *pucSndBufferCur;
uint16_t usSndBufferCount;

uint16_t buf_type = 0;

#define MB_PDU_FUNC_READ_ADDR_OFF               ( MB_PDU_DATA_OFF + 0)
#define MB_PDU_FUNC_READ_REGCNT_OFF             ( MB_PDU_DATA_OFF + 2 )
#define MB_PDU_FUNC_READ_SIZE                   ( 4 )
#define MB_PDU_FUNC_READ_REGCNT_MAX             ( 0x007D )

#define MB_PDU_FUNC_WRITE_ADDR_OFF              ( MB_PDU_DATA_OFF + 0)
#define MB_PDU_FUNC_WRITE_VALUE_OFF             ( MB_PDU_DATA_OFF + 2 )
#define MB_PDU_FUNC_WRITE_SIZE                  ( 4 )

#define MB_PDU_FUNC_WRITE_MUL_ADDR_OFF          ( MB_PDU_DATA_OFF + 0 )
#define MB_PDU_FUNC_WRITE_MUL_REGCNT_OFF        ( MB_PDU_DATA_OFF + 2 )
#define MB_PDU_FUNC_WRITE_MUL_BYTECNT_OFF       ( MB_PDU_DATA_OFF + 4 )
#define MB_PDU_FUNC_WRITE_MUL_VALUES_OFF        ( MB_PDU_DATA_OFF + 5 )
#define MB_PDU_FUNC_WRITE_MUL_SIZE_MIN          ( 5 )
#define MB_PDU_FUNC_WRITE_MUL_REGCNT_MAX        ( 0x0078 )

#define MB_PDU_FUNC_READWRITE_READ_ADDR_OFF     ( MB_PDU_DATA_OFF + 0 )
#define MB_PDU_FUNC_READWRITE_READ_REGCNT_OFF   ( MB_PDU_DATA_OFF + 2 )
#define MB_PDU_FUNC_READWRITE_WRITE_ADDR_OFF    ( MB_PDU_DATA_OFF + 4 )
#define MB_PDU_FUNC_READWRITE_WRITE_REGCNT_OFF  ( MB_PDU_DATA_OFF + 6 )
#define MB_PDU_FUNC_READWRITE_BYTECNT_OFF       ( MB_PDU_DATA_OFF + 8 )
#define MB_PDU_FUNC_READWRITE_WRITE_VALUES_OFF  ( MB_PDU_DATA_OFF + 9 )
#define MB_PDU_FUNC_READWRITE_SIZE_MIN          ( 9 )


//Slave mode:HoldingRegister variables  保持寄存器
uint16_t   usSRegHoldStart_1                            = S_REG_HOLDING_START_1;
uint16_t   usSRegHoldStart_2                            = S_REG_HOLDING_START_2;
uint16_t   usSRegHoldStart_3                            = S_REG_HOLDING_START_3;
uint16_t   usSRegHoldBuf[S_REG_HOLDING_NREGS_END_ADDR]  ;

uint8_t commuintion_flag = 0;   //通讯状态标志位
uint32_t communication_tick = 0;//通讯状态时戳

struct FMB_DGBINFO g_fmb_dbginfo;



/**
 * Modbus slave holding register callback function.
 *
 * @param pucRegBuffer holding register buffer
 * @param usAddress holding register address
 * @param usNRegs holding register number
 * @param eMode read or write
 *
 * @return result
 */
eMBErrorCode eMBRegHoldingCB(uint8_t * pucRegBuffer, uint16_t usAddress,
        uint16_t usNRegs, eMBRegisterMode eMode)
{
    eMBErrorCode    eStatus = MB_ENOERR;
    uint16_t          iRegIndex;
    uint16_t *        pusRegHoldingBuf;
    uint16_t          REG_HOLDING_START_1;    //起始地址
    uint16_t          usRegHoldStart_1;

    pusRegHoldingBuf = usSRegHoldBuf;       //缓冲区
    REG_HOLDING_START_1 = S_REG_HOLDING_START_1;//起始地址

    usRegHoldStart_1 = S_REG_HOLDING_START_1;
    g_fmb_dbginfo.last_comm_time = 0;//time(RT_NULL);;
    /* it already plus one in modbus function method. */
    usAddress--;
    //rt_kprintf("The Address is :%d. The Num is %d.\n ", usAddress, usNRegs);
#if 1

    commuintion_flag = 1;
    communication_tick = rt_tick_get();
    if ((usAddress >= REG_HOLDING_START_1)
            && (usAddress + usNRegs <= MODBUS_MAX))
    {

        //iRegIndex:读取或者写入的地址
        //usNRegs:读取或写入的个数
        iRegIndex = usAddress - usRegHoldStart_1;
        /////第一个区段:模拟量
        while((iRegIndex < SIGNAL) && (usNRegs > 0))
        {
            switch (eMode)
            {
            /* read current register values from the protocol stack. */
            case MB_REG_READ:
                *pucRegBuffer++ = (uint8_t) (pusRegHoldingBuf[iRegIndex] >> 8);
                *pucRegBuffer++ = (uint8_t) (pusRegHoldingBuf[iRegIndex] & 0xFF);
                iRegIndex++;
                usNRegs--;
                break;

            /* write current register values with new values from the protocol stack. */
            case MB_REG_WRITE:
            {
                uint16_t val = 0;
                val = *pucRegBuffer++ << 8;
                val |= *pucRegBuffer++;
                modbus_val_set(iRegIndex, val);
                iRegIndex++;
                usNRegs--;
            }
            }
        }

        /////第二个区段：信号量
        while((iRegIndex < CONTROL) && (usNRegs > 0))
        {
            switch (eMode)
            {
            /* read current register values from the protocol stack. */
            case MB_REG_READ:
                *pucRegBuffer++ = (uint8_t) (pusRegHoldingBuf[iRegIndex] >> 8);
                *pucRegBuffer++ = (uint8_t) (pusRegHoldingBuf[iRegIndex] & 0xFF);
                iRegIndex++;
                usNRegs--;
                break;

            /* write current register values with new values from the protocol stack. */
            case MB_REG_WRITE:
                eStatus = MB_ENOREG;
                return eStatus;         //如果没有return ,即使设置状态位也会不停的循环,所以需要跳出循环
                break;
            }
        }

        /////第三个区段：控制量
        while((iRegIndex < VALUE) && (usNRegs > 0))
        {
            switch (eMode)
            {
            /* read current register values from the protocol stack. */
            case MB_REG_READ:
                *pucRegBuffer++ = (uint8_t) (pusRegHoldingBuf[iRegIndex] >> 8);
                *pucRegBuffer++ = (uint8_t) (pusRegHoldingBuf[iRegIndex] & 0xFF);
                iRegIndex++;
                usNRegs--;
                break;

            /* write current register values with new values from the protocol stack. */
            case MB_REG_WRITE:
            {
                uint8_t byte_num = 0;
                uint16_t val = 0;
                uint8_t stutas = 9;
                stutas = get_cfg_modbus_size(&byte_num,iRegIndex);  //获取该基址需要写入的字节数
                if(RT_EOK == stutas)
                {
                    if((1 == byte_num) || (2 == byte_num))
                    {
                        val = *pucRegBuffer++ << 8;
                        val |= *pucRegBuffer++;
                        write_cfg(iRegIndex, val);
                        iRegIndex++;
                        usNRegs--;
                    }
                    else if (4 == byte_num)
                    {
                        val = *pucRegBuffer++ << 8;
                        val |= *pucRegBuffer++;
                        val |= *pucRegBuffer++ << 24;
                        val |= *pucRegBuffer++ << 16;
                        write_cfg(iRegIndex, val);
                        iRegIndex += 2;
                        usNRegs -= 2;
                    }
                }
                else
                {
                    rt_kprintf("ERROR BYTE_NUM");
                    usNRegs = 0;
                }

            }
            }
        }

        /////第四个区段：定值
        while((iRegIndex < EVENT) && (usNRegs > 0))
        {
            switch (eMode)
            {
            /* read current register values from the protocol stack. */
            case MB_REG_READ:
                *pucRegBuffer++ = (uint8_t) (pusRegHoldingBuf[iRegIndex] >> 8);
                *pucRegBuffer++ = (uint8_t) (pusRegHoldingBuf[iRegIndex] & 0xFF);
                iRegIndex++;
                usNRegs--;
                break;

            /* write current register values with new values from the protocol stack. */
            case MB_REG_WRITE:
            {
                uint8_t byte_num = -1;
                uint32_t val = 0;
                uint8_t data_valid = 0;
                uint8_t sta = 9;
                sta = get_cfg_modbus_size(&byte_num,iRegIndex);  //获取该基址需要写入的字节数
                if((1 == byte_num) || (2 == byte_num))
                {
                    val = *pucRegBuffer++ << 8;
                    val |= *pucRegBuffer++;
                    data_valid = set_fault_cfg(iRegIndex, val);
                    iRegIndex++;
                    usNRegs--;
                    if(data_valid == RT_EINVAL)
                        eStatus = MB_ENOSENSE;
                }
                else if (4 == byte_num)
                {
                    val = *pucRegBuffer++ << 8;
                    val |= *pucRegBuffer++;
                    val |= *pucRegBuffer++ << 24;
                    val |= *pucRegBuffer++ << 16;
                    data_valid = set_fault_cfg(iRegIndex, val);
                    iRegIndex += 2;
                    usNRegs -= 2;
                    if(data_valid == RT_EINVAL)
                        eStatus = MB_ENOSENSE;
                }
                else
                {
                    rt_kprintf("ERROR BYTE_NUM");
                    usNRegs = 0;
                }
            }
            }
        }

        /////第四个区段：事件记录
        while((iRegIndex < EVENT_END) && (usNRegs > 0))
        {
            switch (eMode)
            {
            /* read current register values from the protocol stack. */
            case MB_REG_READ:
                *pucRegBuffer++ = (uint8_t) (pusRegHoldingBuf[iRegIndex] >> 8);
                *pucRegBuffer++ = (uint8_t) (pusRegHoldingBuf[iRegIndex] & 0xFF);
                iRegIndex++;
                usNRegs--;
                break;

            /* write current register values with new values from the protocol stack. */
            case MB_REG_WRITE:
            {
                uint16_t val = 0;
                val = *pucRegBuffer++ << 8;
                val |= *pucRegBuffer++;
                write_cfg(iRegIndex, val);
                iRegIndex++;
                usNRegs--;
            }
            }
        }
        /////第五个区段：远程升级
        while((iRegIndex < OTA_END) && (usNRegs > 0))
        {
            switch (eMode)
            {
            /* read current register values from the protocol stack. */
            case MB_REG_READ:
                *pucRegBuffer++ = (uint8_t) (pusRegHoldingBuf[iRegIndex - 3000] >> 8);
                *pucRegBuffer++ = (uint8_t) (pusRegHoldingBuf[iRegIndex - 3000] & 0xFF);
                iRegIndex++;
                usNRegs--;
                break;

            /* write current register values with new values from the protocol stack. */
            case MB_REG_WRITE:
            {
                uint8_t t_data = 0;
                for(uint8_t i=0; i<usNRegs*2;)
                {
                    t_data = pucRegBuffer[i];
                    pucRegBuffer[i] = pucRegBuffer[i+1];
                    pucRegBuffer[i+1] = t_data;
                    i += 2;
                }
                if(4000 == iRegIndex)
                {
                    OTA_Send_Start_Pack(pucRegBuffer, usNRegs*2);
                    usNRegs = 0;
                }
                else if(4010 == iRegIndex)
                {
                    OTA_Reboot();
                    usNRegs = 0;
                }
                else if(4011 == iRegIndex)
                {
                    OTA_Send_Upgrade_Data(pucRegBuffer, usNRegs*2);
                    usNRegs = 0;
                }

            }
            }
        }
#endif
    }
    else
    {
        g_fmb_dbginfo.app_func_undefine_num++;
        eStatus = MB_ENOREG;
    }

    return eStatus;
}
eMBException
prveMBError2Exception( eMBErrorCode eErrorCode )
{
    eMBException    eStatus;

    switch ( eErrorCode )
    {
        case MB_ENOERR:
            eStatus = MB_EX_NONE;
            break;

        case MB_ENOREG:
            eStatus = MB_EX_ILLEGAL_DATA_ADDRESS;
            break;

        case MB_ETIMEDOUT:
            eStatus = MB_EX_SLAVE_BUSY;
            break;

        case MB_ENOSENSE:
            eStatus = MB_EX_INVALID_DATA;
            break;

        default:
            eStatus = MB_EX_SLAVE_DEVICE_FAILURE;
            break;

    }

    return eStatus;
}
/* 功能码0x03处理函数 */
eMBException
eMBFuncReadHoldingRegister( uint8_t * pucFrame, uint16_t * usLen )
{
    uint16_t          usRegAddress;
    uint16_t          usRegCount;
    uint8_t          *pucFrameCur;

    eMBException    eStatus = MB_EX_NONE;
    eMBErrorCode    eRegStatus;

    if( *usLen == ( MB_PDU_FUNC_READ_SIZE + MB_PDU_SIZE_MIN ) )
    {
        usRegAddress = ( uint16_t )( pucFrame[MB_PDU_FUNC_READ_ADDR_OFF] << 8 );
        usRegAddress |= ( uint16_t )( pucFrame[MB_PDU_FUNC_READ_ADDR_OFF + 1] );
        usRegAddress++;

        usRegCount = ( uint16_t )( pucFrame[MB_PDU_FUNC_READ_REGCNT_OFF] << 8 );
        usRegCount |= ( uint16_t )( pucFrame[MB_PDU_FUNC_READ_REGCNT_OFF + 1] );

        /* Check if the number of registers to read is valid. If not
         * return Modbus illegal data value exception.
         */
        if( ( usRegCount >= 1 ) && ( usRegCount <= MB_PDU_FUNC_READ_REGCNT_MAX ) )
        {
            /* Set the current PDU data pointer to the beginning. */
            pucFrameCur = &pucFrame[MB_PDU_FUNC_OFF];
            *usLen = MB_PDU_FUNC_OFF;

            /* First byte contains the function code. */
            *pucFrameCur++ = MB_FUNC_READ_HOLDING_REGISTER;
            *usLen += 1;

            /* Second byte in the response contain the number of bytes. */
            *pucFrameCur++ = ( uint8_t ) ( usRegCount * 2 );
            *usLen += 1;

            /* Make callback to fill the buffer. */
            eRegStatus = eMBRegHoldingCB( pucFrameCur, usRegAddress, usRegCount, MB_REG_READ );
            /* If an error occured convert it into a Modbus exception. */
            if( eRegStatus != MB_ENOERR )
            {
                eStatus = prveMBError2Exception( eRegStatus );
            }
            else
            {
                *usLen += usRegCount * 2;
            }
        }
        else
        {
            eStatus = MB_EX_ILLEGAL_DATA_VALUE;
        }
    }
    else
    {
        /* Can't be a valid request because the length is incorrect. */
        eStatus = MB_EX_ILLEGAL_DATA_VALUE;
    }
    return eStatus;
}

eMBException
eMBFuncWriteMultipleHoldingRegister( uint8_t * pucFrame, uint16_t * usLen )
{
    uint16_t          usRegAddress;
    uint16_t          usRegCount;
    uint8_t           ucRegByteCount;

    eMBException    eStatus = MB_EX_NONE;
    eMBErrorCode    eRegStatus;

    if( *usLen >= ( MB_PDU_FUNC_WRITE_MUL_SIZE_MIN + MB_PDU_SIZE_MIN ) )
    {
        usRegAddress = ( uint16_t )( pucFrame[MB_PDU_FUNC_WRITE_MUL_ADDR_OFF] << 8 );
        usRegAddress |= ( uint16_t )( pucFrame[MB_PDU_FUNC_WRITE_MUL_ADDR_OFF + 1] );
        usRegAddress++;

        usRegCount = ( uint16_t )( pucFrame[MB_PDU_FUNC_WRITE_MUL_REGCNT_OFF] << 8 );
        usRegCount |= ( uint16_t )( pucFrame[MB_PDU_FUNC_WRITE_MUL_REGCNT_OFF + 1] );

        ucRegByteCount = pucFrame[MB_PDU_FUNC_WRITE_MUL_BYTECNT_OFF];

        if( ( usRegCount >= 1 ) &&
            ( usRegCount <= MB_PDU_FUNC_WRITE_MUL_REGCNT_MAX ) &&
            ( ucRegByteCount == ( uint8_t ) ( 2 * usRegCount ) ) )
        {
            /* Make callback to update the register values. */
            eRegStatus =
                eMBRegHoldingCB( &pucFrame[MB_PDU_FUNC_WRITE_MUL_VALUES_OFF],
                                 usRegAddress, usRegCount, MB_REG_WRITE );

            /* If an error occured convert it into a Modbus exception. */
            if( eRegStatus != MB_ENOERR )
            {
                eStatus = prveMBError2Exception( eRegStatus );
            }
            else
            {
                /* The response contains the function code, the starting
                 * address and the quantity of registers. We reuse the
                 * old values in the buffer because they are still valid.
                 */
                *usLen = MB_PDU_FUNC_WRITE_MUL_BYTECNT_OFF;
            }
        }
        else
        {
            eStatus = MB_EX_ILLEGAL_DATA_VALUE;
        }
    }
    else
    {
        /* Can't be a valid request because the length is incorrect. */
        eStatus = MB_EX_ILLEGAL_DATA_VALUE;
    }
    return eStatus;
}

eMBException
eMBFuncWriteHoldingRegister( uint8_t * pucFrame, uint16_t * usLen )
{
    uint16_t          usRegAddress;
    eMBException    eStatus = MB_EX_NONE;
    eMBErrorCode    eRegStatus;

    if( *usLen == ( MB_PDU_FUNC_WRITE_SIZE + MB_PDU_SIZE_MIN ) )
    {
        usRegAddress = ( uint16_t )( pucFrame[MB_PDU_FUNC_WRITE_ADDR_OFF] << 8 );
        usRegAddress |= ( uint16_t )( pucFrame[MB_PDU_FUNC_WRITE_ADDR_OFF + 1] );
        usRegAddress++;

        /* Make callback to update the value. */
        eRegStatus = eMBRegHoldingCB( &pucFrame[MB_PDU_FUNC_WRITE_VALUE_OFF],
                                      usRegAddress, 1, MB_REG_WRITE );

        /* If an error occured convert it into a Modbus exception. */
        if( eRegStatus != MB_ENOERR )
        {
            eStatus = prveMBError2Exception( eRegStatus );
        }
    }
    else
    {
        /* Can't be a valid request because the length is incorrect. */
        eStatus = MB_EX_ILLEGAL_DATA_VALUE;
    }
    return eStatus;
}

const xMBFunctionHandler xFuncHandlers[] = {

    {MB_FUNC_READ_HOLDING_REGISTER, eMBFuncReadHoldingRegister},
    {MB_FUNC_WRITE_MULTIPLE_REGISTERS, eMBFuncWriteMultipleHoldingRegister},
    {MB_FUNC_WRITE_REGISTER, eMBFuncWriteHoldingRegister},
};

rt_err_t
MBRTUReceive(uint8_t * pucRcvAddress, uint8_t ** pucFrame, uint16_t * pusLength )
{
    RT_ASSERT( mb_RcvBufferPos <= MB_RTU_SIZE_MAX );

    if( ( mb_RcvBufferPos >= MB_RTU_SIZE_MIN )
            && ( crc16(mb_RTU_rx_buf, mb_RcvBufferPos ) == 0 ) )
    {
        *pucRcvAddress = mb_RTU_rx_buf[MB_RTU_ADDR_OFF];

        *pusLength = mb_RcvBufferPos - MB_RTU_PDU_OFF - MB_RTU_SIZE_CRC ;

        *pucFrame = &mb_RTU_rx_buf[MB_RTU_PDU_OFF];
        return RT_EOK;
    }
    else
    {
        return RT_ERROR;
    }
}

eMBErrorCode
eMBRTUSend( uint8_t ucSlaveAddress, const uint8_t * pucFrame, uint16_t usLength )
{
    eMBErrorCode    eStatus = MB_ENOERR;
    uint16_t          usCRC16;

    /* Check if the receiver is still in idle state. If not we where to
     * slow with processing the received frame and the master sent another
     * frame on the network. We have to abort sending the frame.
     */
    /* First byte before the Modbus-PDU is the slave address. */
    pucSndBufferCur = ( uint8_t * ) pucFrame - 1;
    usSndBufferCount = 1;

    /* Now copy the Modbus-PDU into the Modbus-Serial-Line-PDU. */
    pucSndBufferCur[MB_RTU_ADDR_OFF] = ucSlaveAddress;
    usSndBufferCount += usLength;

    /* Calculate CRC16 checksum for Modbus-Serial-Line-PDU. */
    usCRC16 = crc16(pucSndBufferCur, usSndBufferCount );
    mb_RTU_rx_buf[usSndBufferCount++] = ( uint8_t )( usCRC16 >> 8 );
    mb_RTU_rx_buf[usSndBufferCount++] = ( uint8_t )( usCRC16 & 0xFF );

#ifdef USING_MB_RTU_MSG_PRINT
    rt_kprintf("MB_TX = ");
    for (uint16_t i = 0; i < usSndBufferCount; ++i)
    {
        rt_kprintf("%02X ",ucRTUBuf[i]);
    }
    rt_kprintf("\n\n");
#endif

    //TODO:发送数据出去
//    rt_kprintf("[%d]", rt_tick_get());
//    show_arr("modbus tx", mb_RTU_rx_buf, usSndBufferCount);
    rt_uart_send(rx_msg.uart_no, mb_RTU_rx_buf, usSndBufferCount);


//    vMBPortSerialEnable( FALSE, TRUE);

    return eStatus;
}

/* modbus接收报文回调函数 */
void modbus_rx_callback(void)
{
    //释放信号量，线程中去获取报文
//    rt_sem_release(&modbus_deal);
}


uint16_t ucMBAddress = 1;
void modbus_deal_thread(void *parameter)
{
    uint8_t   *ucMBFrame;
    uint8_t    ucRcvAddress;
    uint8_t    ucFunctionCode;
    uint16_t   usLength;
    eMBException eException;

    rt_err_t eStatus = RT_EOK;

    ucMBAddress = ctu_cfg.modbus_slave_addr;

    while(1)
    {
        rt_mq_recv(&uart_mb_mq, &rx_msg, sizeof(rx_msg), RT_WAITING_FOREVER);
        mb_RcvBufferPos = rx_msg.len;
        uart_read(rx_msg.uart_no, mb_RTU_rx_buf, mb_RcvBufferPos);
//        rt_kprintf("[%d]", rt_tick_get());
//        show_arr("modbus rx", mb_RTU_rx_buf, mb_RcvBufferPos);
        rt_thread_mdelay(2);
//        mb_RcvBufferPos = mb_queue_get_rx_buf(mb_RTU_rx_buf, &buf_type);
        eStatus = MBRTUReceive( &ucRcvAddress, &ucMBFrame, &usLength );
        if(eStatus == RT_EOK)
        {
            if( ( ucRcvAddress == ucMBAddress ) || ( ucRcvAddress == MB_ADDRESS_BROADCAST ) )
            {
                ucFunctionCode = ucMBFrame[MB_PDU_FUNC_OFF];
                eException = MB_EX_ILLEGAL_FUNCTION;
                for( uint8_t i = 0; i < countof(xFuncHandlers); i++ )
                {
                    /* No more function handlers registered. Abort. */
                    if( xFuncHandlers[i].ucFunctionCode == 0 )
                    {
                        break;
                    }
                    else if( xFuncHandlers[i].ucFunctionCode == ucFunctionCode )
                    {
                        eException = xFuncHandlers[i].pxHandler( ucMBFrame, &usLength );
                        break;
                    }
                }
                /* If the request was not sent to the broadcast address we
                 * return a reply. */
                if( ucRcvAddress != MB_ADDRESS_BROADCAST )
                {
                    if( eException == MB_EX_INVALID_DATA )
                    {
                        eStatus = MB_ENOSENSE;
                        continue;
                    }
                    if( eException != MB_EX_NONE )
                    {
                        /* An exception occured. Build an error frame. */
                        usLength = 0;
                        ucMBFrame[usLength++] = ( uint8_t )( ucFunctionCode | MB_FUNC_ERROR );
                        ucMBFrame[usLength++] = eException;
                    }

                    eStatus = eMBRTUSend( ucMBAddress, ucMBFrame, usLength );
                }
            }
        }
    }
}
