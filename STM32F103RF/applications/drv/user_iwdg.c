#include "user_iwdg.h"
#include <rtthread.h>
#include <rtdevice.h>
#include "event_deal.h"
#include "user_rtc.h"

//#include "pin.h"

#define WDT_DEVICE_NAME    "wdt"    /* 看门狗设备名称 */
static rt_device_t wdg_dev; /* 看门狗设备句柄 */

int set_iwdg_timeout(int val)
{
    if(rt_device_control(wdg_dev, RT_DEVICE_CTRL_WDT_SET_TIMEOUT, &val) !=RT_EOK)
    {
        rt_kprintf("Set iwdg timeout faied\n");
        return RT_ERROR;
    }
    return RT_EOK;
}

int user_iwdg_init(void)
{
    rt_uint32_t timeout = 10; /* 溢出时间，单位：秒*/

    /* 根据设备名称查找看门狗设备，获取设备句柄 */
    wdg_dev = rt_device_find(WDT_DEVICE_NAME);
    if (!wdg_dev)
    {
        rt_kprintf("find wdg_dev failed!\n");
        return RT_ERROR;
    }
    /* 初始化设备 */
    if (rt_device_init(wdg_dev) != RT_EOK)
    {
        rt_kprintf("wdg_dev init error\n");
    }

    /* 设置看门狗溢出时间 */
    if (rt_device_control(wdg_dev, RT_DEVICE_CTRL_WDT_SET_TIMEOUT, &timeout) != RT_EOK)
    {
        rt_kprintf("set wdg_dev timeout failed!\n");
        return RT_ERROR;
    }
    /* 启动看门狗 */
    if (rt_device_control(wdg_dev, RT_DEVICE_CTRL_WDT_START, RT_NULL) != RT_EOK)
    {
        rt_kprintf("start wdg_dev failed!\n");
        return -RT_ERROR;
    }
    /* 设置空闲线程回调函数 */
    //rt_thread_idle_sethook(idle_hook);

    return 1;
}
INIT_COMPONENT_EXPORT(user_iwdg_init);      //此处修改为设备初始化之后，测试发现版级初始化不能够完成看门狗初始化

//喂狗
void iwdg_entry(void)
{
    rt_device_control(wdg_dev, RT_DEVICE_CTRL_WDT_KEEPALIVE, NULL);
}

