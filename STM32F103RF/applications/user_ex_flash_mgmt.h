/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-26     IP155       the first version
 */
#ifndef APPLICATIONS_USER_EX_FLASH_MGMT_H_
#define APPLICATIONS_USER_EX_FLASH_MGMT_H_

//总扇数， 外部FLASH大小
#define EXTFLASH_TOTAL_SIZE     (8*1024*1024)
#define EXTFLASH_PAGE_SIZE      (4096)
#define EXTFLASH_PAGE_NUM_MAX   (EXTFLASH_TOTAL_SIZE/EXTFLASH_PAGE_SIZE)    //共2048个扇

// 系统参数
#define CTU_MAX                 EXTFLASH_PAGE_SIZE
#define CTUCFG_ADDR_A           0                       // [扇区0]：A区参数
#define CTUCFG_ADDR_B           1*EXTFLASH_PAGE_SIZE    // [扇区1]：B区参数
// 故障事件记录
#define FAULT_DETAIL_A_ADDR     2 *EXTFLASH_PAGE_SIZE
#define FAULT_EVENT_A_ADDR      3 *EXTFLASH_PAGE_SIZE
#define FAULT_DETAIL_B_ADDR     4 *EXTFLASH_PAGE_SIZE
#define FAULT_EVENT_B_ADDR      5 *EXTFLASH_PAGE_SIZE
// 系统事件记录
#define SYS_DETAIL_A_ADDR       6 *EXTFLASH_PAGE_SIZE
#define SYS_EVENT_A_ADDR        7 *EXTFLASH_PAGE_SIZE
#define SYS_DETAIL_B_ADDR       8 *EXTFLASH_PAGE_SIZE
#define SYS_EVENT_B_ADDR        9 *EXTFLASH_PAGE_SIZE
// 预留事件记录1
#define RES1_DETAIL_A_ADDR      10*EXTFLASH_PAGE_SIZE
#define RES1_EVENT_A_ADDR       11*EXTFLASH_PAGE_SIZE
#define RES1_DETAIL_B_ADDR      12*EXTFLASH_PAGE_SIZE
#define RES1_EVENT_B_ADDR       13*EXTFLASH_PAGE_SIZE
// 预留事件记录2
#define RES2_DETAIL_A_ADDR      14*EXTFLASH_PAGE_SIZE
#define RES2_EVENT_A_ADDR       15*EXTFLASH_PAGE_SIZE
#define RES2_DETAIL_B_ADDR      16*EXTFLASH_PAGE_SIZE
#define RES2_EVENT_B_ADDR       17*EXTFLASH_PAGE_SIZE
// 故障定值
#define FAULT_CTU_MAX           EXTFLASH_PAGE_SIZE
#define FAULT_CFG_ADDR_A        18*EXTFLASH_PAGE_SIZE   // [扇区18]：A区故障参数
#define FAULT_CFG_ADDR_B        19*EXTFLASH_PAGE_SIZE   // [扇区19]：B区故障参数

// 甲醇消耗总量
#define CH3OH_USED_ADDR_A       1790*EXTFLASH_PAGE_SIZE   // [扇区1790]：A区甲醇消耗总量
#define CH3OH_USED_ADDR_B       1791*EXTFLASH_PAGE_SIZE   // [扇区1791]：A区甲醇消耗总量

// 升级区
#define OTA_UPGRADE_DETAIL      1792*EXTFLASH_PAGE_SIZE // 4KB，用于存放升级摘要
#define OTA_UPGRADE_PACK        1793*EXTFLASH_PAGE_SIZE // 升级文件1793~2048，共1020KB大小
#endif /* APPLICATIONS_USER_EX_FLASH_MGMT_H_ */


