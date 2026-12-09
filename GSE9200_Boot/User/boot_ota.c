#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "boot_ota.h"
#include "user_ex_flash_mgmt.h"
#include "w25q64.h"
#include "crc32.h"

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

uint8_t Upgrade_Data[EXTFLASH_PAGE_SIZE] = {0};







uint8_t OTA_Upgrade_Data_CRC_Check(uint32_t File_Size, uint32_t RxCRC32)
{
    uint32_t Check_Size = 0;
    uint32_t Check_Addr = OTA_UPGRADE_PACK;
    uint32_t Check_CRC32 = 0;

    sf_reset_crc();
    while((Check_Size+EXTFLASH_PAGE_SIZE) <= File_Size)
    {
        W25Q64_Read(Upgrade_Data, Check_Addr, EXTFLASH_PAGE_SIZE);
        Check_CRC32 = sf_crc_accumulate(Upgrade_Data, EXTFLASH_PAGE_SIZE);
        Check_Size += EXTFLASH_PAGE_SIZE;
        Check_Addr += EXTFLASH_PAGE_SIZE;
    }
    if(Check_Size != File_Size)
    {
        W25Q64_Read(Upgrade_Data, Check_Addr, File_Size-Check_Size);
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

void OTA_Data_Write_In(uint32_t Addr, uint8_t *Data, uint32_t Data_Size)
{
  uint32_t DATA_32 = 0;       //记录每次写入的数据（4字节）
  uint32_t DATA_Idx = 0;      //记录写入的字节数
  uint32_t DATA_ADDR = Addr;  //写入的地址
  
  Data_Size = ((Data_Size+3)/4) * 4;
  
  while((DATA_Idx+4) <= Data_Size)
  {
    memcpy(&DATA_32, &Data[DATA_Idx], 4);
    if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, DATA_ADDR, DATA_32) == HAL_OK) 
    {
      DATA_ADDR = DATA_ADDR + 4;
      DATA_Idx = DATA_Idx + 4;
    } 
    else 
    {
        /*写入出错，返回，实际应用中可加入处理 */
        return ;
    }
  }
}

void OTA_Upgrade_Data_Write(uint32_t File_Size)
{
    uint32_t Check_Size = 0;
    uint32_t Check_Addr = OTA_UPGRADE_PACK;
    uint32_t Check_CRC32 = 0;


    while((Check_Size+EXTFLASH_PAGE_SIZE) <= File_Size)
    {
        // 从外部FLASH读取
        W25Q64_Read(Upgrade_Data, Check_Addr, EXTFLASH_PAGE_SIZE);
        // 写到内部FLASH
        OTA_Data_Write_In(FLASH_APP1_ADDR+Check_Addr-OTA_UPGRADE_PACK, Upgrade_Data, EXTFLASH_PAGE_SIZE);
        
        Check_Size += EXTFLASH_PAGE_SIZE;
        Check_Addr += EXTFLASH_PAGE_SIZE;
    }
    if(Check_Size != File_Size)
    {
      W25Q64_Read(Upgrade_Data, Check_Addr, File_Size-Check_Size);
      OTA_Data_Write_In(FLASH_APP1_ADDR+Check_Addr-OTA_UPGRADE_PACK, Upgrade_Data, File_Size-Check_Size);

    }

}


void OTA_Updata(void)
{
  uint32_t NbrOfPage = 0x00;      //记录写入多少页
  uint32_t SECTORError = 0;
 
  
  /* 解锁 */
  HAL_FLASH_Unlock();
  
  static FLASH_EraseInitTypeDef EraseInitStruct;
  /* 计算要擦除多少也 */
  NbrOfPage = Start_Pack.File_Size / FLASH_PAGE_SIZE;
  EraseInitStruct.TypeErase     = FLASH_TYPEERASE_PAGES;
  EraseInitStruct.NbPages       = NbrOfPage;
  EraseInitStruct.PageAddress   = FLASH_APP1_ADDR;
  
  if (HAL_FLASHEx_Erase(&EraseInitStruct, &SECTORError) != HAL_OK) 
  {
    /*擦除出错，返回，实际应用中可加入处理 */
    return ;
  }
  
  /* 向内部FLASH写入数据 */
  OTA_Upgrade_Data_Write(Start_Pack.File_Size);

  HAL_FLASH_Lock();

}




void OTA_Check(void)
{
  uint32_t i = 0;
  
  W25Q64_Read((uint8_t *)&Start_Pack, OTA_UPGRADE_DETAIL, sizeof(Start_Pack));
  
  printf("Product_Type:     %d\r\n", Start_Pack.Product_Type);
  printf("Upgrade_Type:     %d\r\n", Start_Pack.Upgrade_Type);
  printf("File_Version:     %d\r\n", Start_Pack.File_Version);
  printf("File_Divide_Size: %d\r\n", Start_Pack.File_Divide_Size);
  printf("File_All_Divids : %d\r\n", Start_Pack.File_All_Divids);
  printf("File_Size:        %d\r\n", Start_Pack.File_Size);
  printf("File_CRC:         0x%08x\r\n", Start_Pack.File_CRC);
  
  printf("Check_Sta:        %d\r\n", Start_Pack.Check_Sta);
  printf("File_New:         %d\r\n", Start_Pack.File_New);
  
  if(1 == Start_Pack.File_New)
  {
    if(0 == OTA_Upgrade_Data_CRC_Check(Start_Pack.File_Size, Start_Pack.File_CRC))
    {
      printf("[Boot]:App File CRC Check OK\r\n");


      printf("[Boot]:Start Upgrade App\r\n");
      OTA_Updata();
      printf("[Boot]:Upgrade App OK\r\n");
      
      Start_Pack.File_New = 0;
      BSP_W25Qx_Write((uint8_t *)&Start_Pack, OTA_UPGRADE_DETAIL, sizeof(Start_Pack));
    }
    else
    {
      printf("[Boot]:App File CRC Check ERROR\r\n");
    }
  }
  else
  {
    printf("[Boot]:NO New App File\r\n");
  }
  

  


  
}
