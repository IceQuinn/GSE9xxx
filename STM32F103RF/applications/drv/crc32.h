#ifndef _CRC32_H_INCLUDE__
#define _CRC32_H_INCLUDE__

#include "drv_common.h"


uint32_t getCRC32(void* buf, int nLength);

void sf_reset_crc(void);

uint32_t sf_crc_accumulate(void* buf, uint32_t nLength);

#endif


