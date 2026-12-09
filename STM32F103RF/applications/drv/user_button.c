/*
*********************************************************************************************************
*
*	模块名称 : 按键驱动模块
*	文件名称 : user_button.c
*	版    本 : V1.0
*	说    明 : 头文件
*	修改记录 :
*		版本号  日期    作者    说明
*
*********************************************************************************************************
*/
#include <rtthread.h>
#include <rtdevice.h>
#include "multi_button.h"
#include <drv_common.h>
#include "user_button.h"


extern uint8_t power_flag;

static struct button btn_enter;

/* 启动、停止按钮 */
#define START_UP_BTN    GET_PIN(B, 4)
uint16_t btn_sta        = BTN_PRESS_IDLE;

uint16_t get_btn_sta(void)
{
    return btn_sta;
}


/* 按键电平读取 */
static uint8_t btn_enter_read_pin(void)
{
    return rt_pin_read(START_UP_BTN);
}

/* 按键回调函数 */
static void btn_pressdown_cb(void *btn)
{
    if(&btn_enter == btn)
    {
        // 按键按下
        btn_sta = BTN_PRESS_DOWN;
        rt_kprintf("BUTTON press down\n");
    }
    return ;
}
static void btn_pressup_cb(void *btn)
{
    if(&btn_enter == btn)
    {
        // 按键弹起
        btn_sta = BTN_PRESS_UP;
        rt_kprintf("BUTTON press up\n");
    }
    return ;
}




int multi_button_init(void)
{
    /* low level drive */
    rt_pin_mode(START_UP_BTN,	PIN_MODE_INPUT_PULLUP);
	/* 初始化按键对象，绑定按键的GPIO电平读取接口，后一个参数设置有效触发电平 */
    button_init(&btn_enter, btn_enter_read_pin, PIN_LOW);
	/* 注册按键事件 */
	button_attach(&btn_enter,	PRESS_DOWN, btn_pressdown_cb);
	button_attach(&btn_enter,   PRESS_UP, btn_pressup_cb);
	/* 启动按键 */
    button_start (&btn_enter);

    return RT_EOK;
}

/* 按键扫描线程 */
void btn_thread_entry(void* p)
{
    multi_button_init();
    while(1)
    {
        /* 5ms */
       rt_thread_mdelay(5);

        /* 每5ms扫描一次按键 */
        button_ticks();
    }
}
