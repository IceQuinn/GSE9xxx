#ifndef __USER_SPI_H__
#define __USER_SPI_H__

#include "board.h"
#include <drivers/pin.h>
#include "drv_spi.h"

/* 外部flash SPI2 */
#define W25Q64_SPI		SPI2


/* 8M FLASH芯片W25Q64 */
#define W25Q64_SPI_NAME				"spi2"
#define SPI_W25Q64_DEVICE_NAME		"spi20"
#define W25Q64_NSS_GPIO_PORT        GPIOB
#define W25Q64_NSS_GPIO_PIN			GPIO_PIN_12	


/* 获得SPI片选管脚的映射编号 */
#define W25Q64_NSS_PIN     GET_PIN(B, 12)

int rt_hw_w25q64_init(void);

void MX_SPI1_Init(void);

extern SPI_HandleTypeDef hspi1;

#endif  /* __USER_SPI_H__ */
