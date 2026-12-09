/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-18     IP155       the first version
 */

#include "user_hw_crc32.h"

CRC_HandleTypeDef g_hcrc;
static int CRC_Init(void)
{
    g_hcrc.Instance = CRC;
    HAL_CRC_Init(&g_hcrc);
    return RT_EOK;
}
INIT_COMPONENT_EXPORT(CRC_Init);

/* 计算一次CRC,注意：需要保证缓冲区是按4字节对其，不足4个字节按4个字节来，后面的数据补0 */
uint32_t crc32_calc(uint32_t* pBuffer, uint32_t BufferLength)
{
    return HAL_CRC_Calculate(&g_hcrc, pBuffer, BufferLength);
}

/* 复位crc计算 */
void hw_reset_crc(void)
{
    __HAL_CRC_DR_RESET(&g_hcrc);
}
/* 连续计算CRC,注意：需要保证缓冲区是按4字节对其 */
uint32_t hw_crc_accumulate(uint32_t* pBuffer, uint32_t BufferLength)
{
    return HAL_CRC_Accumulate(&g_hcrc, pBuffer, BufferLength);
}

void HAL_CRC_MspInit(CRC_HandleTypeDef *hcrc)
{
    if(hcrc->Instance == CRC)
    {
        __HAL_RCC_CRC_CLK_ENABLE();
    }
}

void HAL_CRC_MspDeInit(CRC_HandleTypeDef *hcrc)
{
    if(hcrc->Instance == CRC)
    {
        __HAL_RCC_CRC_CLK_DISABLE();
    }
}
