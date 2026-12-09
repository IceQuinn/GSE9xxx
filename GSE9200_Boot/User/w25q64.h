#ifndef __W25Q64_H
#define __W25Q64_H

#include "main.h"

void W25Q64_Init(void);

uint8_t W25Q64_Read_Status_Register(void);

void W25Q64_Read(uint8_t *pData, uint32_t Addr, uint16_t Size);
uint8_t BSP_W25Qx_Write(uint8_t* pData, uint32_t WriteAddr, uint32_t Size);

#endif

