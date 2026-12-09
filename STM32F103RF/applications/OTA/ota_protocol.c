/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-08-15     IP155       the first version
 */
#include "ota_protocol.h"
#include "user_ex_flash_mgmt.h"
#include "user_flash.h"
#include "crc32.h"
#include <drv_common.h>
#include <string.h>
#include "user_modbus.h"

#pragma pack(1) //一字节对齐

struct Start_Pack_str
{
    uint16_t Product_Type;  // 产品代号，1水氢级，2其他
    uint16_t Upgrade_Type;  // 升级类型，1:Boot，2:App
    uint16_t File_Version;  // 升级文件版本
    uint16_t File_Divide_Size;  // 分片大小
    uint16_t File_All_Divids;   // 总分片大小
    uint32_t File_Size;     // 程序总大小
    uint32_t File_CRC;      // 程序CRC

    uint16_t Check_Sta;     // 整包校验结果
    uint16_t File_New;      // 新包标志位
};

#pragma pack() //一字节对齐

struct Start_Pack_str Start_Pack = {0};

enum{
    OTA_IDLE,           // 空闲
    OTA_RX_START_PACK,  // 收到启动升级包
    OTA_RX_DIVIDE_PACK, // 收到分包,包括收完后校验
//    OTA_RX_CLC_CRC,     // CRC请求
    OTA_START_UPGRADE,  // 启动升级
};
uint8_t OTA_Sta = OTA_IDLE;

/* 事件控制块 */
static struct rt_event g_event_ota;
#define EVENT_OTA_NAME  "OTA"

#define EVENT_RX_OTA    (1 << 0)
#define EVENT_TX_OTA    (1 << 1)

uint8_t Upgrade_Data[EXTFLASH_PAGE_SIZE] = {0};
uint32_t Upgrade_Data_Idx = 0;
uint32_t Flash_Write_Addr = OTA_UPGRADE_PACK;


void OTA_Init(void)
{
    /* 初始化事件对象 */
    rt_event_init(&g_event_ota, EVENT_OTA_NAME, RT_IPC_FLAG_PRIO);
}

void OTA_Show_Pack_Detail(void)
{
    rt_kprintf("Product_Type:     %d\n", Start_Pack.Product_Type);
    rt_kprintf("Upgrade_Type:     %d\n", Start_Pack.Upgrade_Type);
    rt_kprintf("File_Version:     %d\n", Start_Pack.File_Version);
    rt_kprintf("File_Divide_Size: %d\n", Start_Pack.File_Divide_Size);
    rt_kprintf("File_All_Divids : %d\n", Start_Pack.File_All_Divids);
    rt_kprintf("File_Size:        %d\n", Start_Pack.File_Size);
    rt_kprintf("File_CRC:         0x%08x\n", Start_Pack.File_CRC);
}

void OTA_Start_Pack_Deal(void)
{
    OTA_Show_Pack_Detail();
    uint32_t Erase_Size = 0;
    Erase_Size = Start_Pack.File_Size;
    flash_erase(OTA_UPGRADE_PACK, Erase_Size);
    Start_Pack.File_New = 0;
    Start_Pack.Check_Sta = 0;

    //清除升级中的相关标志位
    Upgrade_Data_Idx = 0;
    Flash_Write_Addr = OTA_UPGRADE_PACK;

    OTA_Sta = OTA_RX_DIVIDE_PACK;
    rt_kprintf("[%d]OTA_Start_Pack_Deal OK\n", rt_tick_get());
}



// 升级包
struct File_Divide_Pack_Str
{
    uint16_t File_Divide_idx;       // 分包序号
    uint16_t File_Divide_Len;       // 分包长度
    uint8_t  File_Divide_Data[240]; // 升级包
};
struct File_Divide_Pack_Str File_Divide_Pack = {0};

uint8_t OTA_Upgrade_Data_CRC_Check(uint32_t File_Size, uint32_t RxCRC32)
{
    uint32_t Check_Size = 0;
    uint32_t Check_Addr = OTA_UPGRADE_PACK;
    uint32_t Check_CRC32 = 0;

    sf_reset_crc();
    while((Check_Size+EXTFLASH_PAGE_SIZE) <= File_Size)
    {
        flash_read(Check_Addr, Upgrade_Data, EXTFLASH_PAGE_SIZE);
        Check_CRC32 = sf_crc_accumulate(Upgrade_Data, EXTFLASH_PAGE_SIZE);
        Check_Size += EXTFLASH_PAGE_SIZE;
        Check_Addr += EXTFLASH_PAGE_SIZE;
    }
    if(Check_Size != File_Size)
    {
        flash_read(Check_Addr, Upgrade_Data, File_Size-Check_Size);
        Check_CRC32 = sf_crc_accumulate(Upgrade_Data, File_Size-Check_Size);
    }
    if(RxCRC32 == Check_CRC32)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}

void OTA_Upgrade_Data_Show(void)
{
    rt_kprintf("[%d]File_Divide_idx:  %d\n", rt_tick_get(), File_Divide_Pack.File_Divide_idx);
    rt_kprintf("File_Divide_Len:  %d\n", File_Divide_Pack.File_Divide_Len);
//    for(uint8_t i=0; i<File_Divide_Pack.File_Divide_Len; i++)
//    {
//        rt_kprintf("%02x ", File_Divide_Pack.File_Divide_Data[i]);
//    }
//    rt_kprintf("\n");
}

void OTA_Upgrade_Data_Deal(void)
{
    OTA_Upgrade_Data_Show();
    if((Upgrade_Data_Idx+File_Divide_Pack.File_Divide_Len) < EXTFLASH_PAGE_SIZE)
    {
        memcpy(&Upgrade_Data[Upgrade_Data_Idx], File_Divide_Pack.File_Divide_Data, File_Divide_Pack.File_Divide_Len);
        Upgrade_Data_Idx += File_Divide_Pack.File_Divide_Len;
        rt_kprintf("[<4096]Flash_Write_Addr = 0x%08X, Upgrade_Data_Idx = %d\n", Flash_Write_Addr, Upgrade_Data_Idx);
    }
    else if ((Upgrade_Data_Idx+File_Divide_Pack.File_Divide_Len) == EXTFLASH_PAGE_SIZE)
    {
        memcpy(&Upgrade_Data[Upgrade_Data_Idx], File_Divide_Pack.File_Divide_Data, File_Divide_Pack.File_Divide_Len);
        flash_write(Flash_Write_Addr, Upgrade_Data, EXTFLASH_PAGE_SIZE);
        rt_kprintf("[=4096]Flash_Write_Addr = 0x%08X, Upgrade_Data_Idx = %d\n", Flash_Write_Addr, (Upgrade_Data_Idx+File_Divide_Pack.File_Divide_Len));
        Flash_Write_Addr += EXTFLASH_PAGE_SIZE;
        Upgrade_Data_Idx = 0;
    }
    else
    {
        memcpy(&Upgrade_Data[Upgrade_Data_Idx], File_Divide_Pack.File_Divide_Data, EXTFLASH_PAGE_SIZE - Upgrade_Data_Idx);
        flash_write(Flash_Write_Addr, Upgrade_Data, EXTFLASH_PAGE_SIZE);
        Flash_Write_Addr += EXTFLASH_PAGE_SIZE;

        rt_kprintf("[>4096]Flash_Write_Addr = 0x%08X, Upgrade_Data_Idx = %d\n", Flash_Write_Addr, Upgrade_Data_Idx);

        Upgrade_Data_Idx = File_Divide_Pack.File_Divide_Len - (EXTFLASH_PAGE_SIZE - Upgrade_Data_Idx);
        memcpy(&Upgrade_Data[0], File_Divide_Pack.File_Divide_Data, Upgrade_Data_Idx);
    }

    if(File_Divide_Pack.File_Divide_idx == Start_Pack.File_All_Divids)
    {
        // 最后一包需要保存
        flash_write(Flash_Write_Addr, Upgrade_Data, EXTFLASH_PAGE_SIZE);
        Flash_Write_Addr += Upgrade_Data_Idx;

        // 判断长度+判断CRC
        if((Start_Pack.File_Size == (Flash_Write_Addr-OTA_UPGRADE_PACK))
                && (0 == OTA_Upgrade_Data_CRC_Check(Start_Pack.File_Size, Start_Pack.File_CRC)))
        {
            rt_kprintf("File CRC Check OK\n");
            Start_Pack.Check_Sta = 1;
            Start_Pack.File_New = 1;
            set_modbus_value(FILE_CRC_OUT-3000, Start_Pack.Check_Sta);
            flash_erase(OTA_UPGRADE_DETAIL, EXTFLASH_PAGE_SIZE);
            flash_write(OTA_UPGRADE_DETAIL, &Start_Pack, sizeof(Start_Pack));

        }
        else
        {
            rt_kprintf("File CRC Check ERROR\n");
            Start_Pack.Check_Sta = 0;
            Start_Pack.File_New = 0;
        }
    }
    rt_kprintf("[%d]OTA_Upgrade_Data_Deal OK\n", rt_tick_get());
}

void OTA_Start_Upgrade(void)
{
    rt_kprintf("[%d] App:Start upgrade in Boot\n", rt_tick_get());
    rt_thread_mdelay(1000);
    reboot();
}

uint32_t Event_Flg = 0;
void OTA_Protocol_Thread(void *Para)
{
    OTA_Init();
    while(1)
    {
        rt_event_recv(&g_event_ota, EVENT_RX_OTA, RT_EVENT_FLAG_OR | RT_EVENT_FLAG_CLEAR, RT_WAITING_FOREVER, &Event_Flg);
        switch (OTA_Sta) {
            case OTA_IDLE:
                break;
            case OTA_RX_START_PACK:
                OTA_Start_Pack_Deal();
                break;
            case OTA_RX_DIVIDE_PACK:
                OTA_Upgrade_Data_Deal();
                break;
            case OTA_START_UPGRADE:
                OTA_Start_Upgrade();
                break;
            default:
                break;
        }
        rt_event_send(&g_event_ota, EVENT_TX_OTA);
    }
}

// 握手包，传输产品代号、升级类型、升级文件版本、分片大小、程序总包大小、程序总包CRC
void OTA_Send_Start_Pack(uint8_t *Pack, uint8_t Pack_Size)
{
    rt_kprintf("[%d]OTA_Send_Start_Pack, Pack_Size = %d\n", rt_tick_get(), Pack_Size);
    memcpy(&Start_Pack, Pack, Pack_Size);
    Start_Pack.File_New = 0;

    OTA_Sta = OTA_RX_START_PACK;

    rt_event_send(&g_event_ota, EVENT_RX_OTA);

    rt_event_recv(&g_event_ota, EVENT_TX_OTA, RT_EVENT_FLAG_OR | RT_EVENT_FLAG_CLEAR, RT_WAITING_FOREVER, &Event_Flg);
}


// 升级包
void OTA_Send_Upgrade_Data(uint8_t *Data, uint8_t Data_Size)
{
    rt_kprintf("[%d]OTA_Send_Upgrade_Data, Data_Size = %d\n", rt_tick_get(), Data_Size);
    memcpy(&File_Divide_Pack, Data, Data_Size);

    OTA_Sta = OTA_RX_DIVIDE_PACK;

    rt_event_send(&g_event_ota, EVENT_RX_OTA);

    rt_event_recv(&g_event_ota, EVENT_TX_OTA, RT_EVENT_FLAG_OR | RT_EVENT_FLAG_CLEAR, RT_WAITING_FOREVER, (rt_uint32_t *)&Event_Flg);
}

// 获取CRC校验结果
uint8_t OTA_Get_CRC_Result(void)
{
    return Start_Pack.Check_Sta;
}

void OTA_Reboot(void)
{
    OTA_Sta = OTA_START_UPGRADE;
    rt_event_send(&g_event_ota, EVENT_RX_OTA);
}
