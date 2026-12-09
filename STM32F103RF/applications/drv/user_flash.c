#include "user_flash.h"
#include "user_spi.h"
#include "spi_flash_sfud.h"

sfud_flash *sfud_dev = RT_NULL;

struct rt_mutex flash_handle;     //操作FLASH互斥量，同时只能有一个位置调用
const char flh_mtx_name[RT_NAME_MAX] = "flh_mtx";

void flash_init(void)
{
    rt_hw_w25q64_init();

    if(RT_EOK != rt_mutex_init(&flash_handle, flh_mtx_name, RT_NULL))
    {
        rt_kprintf("%s init FAILED!!!\n", flh_mtx_name);
    }

    sfud_dev = rt_sfud_flash_find(SPI_W25Q64_DEVICE_NAME); // 获取 sfud_dev
    if(RT_NULL == sfud_dev)
    {
        rt_kprintf("find w25q64 failed \n");
    }
}

int flash_erase(uint32_t flashaddr, uint32_t len)
{
    rt_mutex_take(&flash_handle, RT_WAITING_FOREVER);
    sfud_err result = SFUD_SUCCESS;

    result = sfud_erase(sfud_dev, flashaddr, len);
    if(result != SFUD_SUCCESS)
    {
        rt_kprintf("read from w25q64 error \n");
    }
    rt_mutex_release(&flash_handle);
    return 0;
}

int flash_write(uint32_t flashaddr, void* data, uint32_t len)
{
    rt_mutex_take(&flash_handle, RT_WAITING_FOREVER);
    sfud_err result = SFUD_SUCCESS;

    result = sfud_erase_write(sfud_dev, flashaddr, len, data);
    if(result != SFUD_SUCCESS)
    {
        rt_kprintf("sfud_read/write from w25q64 error \n");
    }
    rt_mutex_release(&flash_handle);
    return 0;
}

int flash_write_without_erase(uint32_t flashaddr, void* data, uint32_t len)
{
    rt_mutex_take(&flash_handle, RT_WAITING_FOREVER);
    sfud_err result = SFUD_SUCCESS;

    result = sfud_write(sfud_dev, flashaddr, len, data);
    if(result != SFUD_SUCCESS)
    {
        rt_kprintf("sfud_read/write from w25q64 error \n");
    }
    rt_mutex_release(&flash_handle);
    return 0;
}

int flash_read(uint32_t flashaddr, void* data, uint32_t len)
{
    rt_mutex_take(&flash_handle, RT_WAITING_FOREVER);
    sfud_err result = SFUD_SUCCESS;

    result = sfud_read(sfud_dev, flashaddr, len, data);
    if(result != SFUD_SUCCESS)
    {
        rt_kprintf("read from w25q64 error \n");
    }
    rt_mutex_release(&flash_handle);
    return 0;
}



