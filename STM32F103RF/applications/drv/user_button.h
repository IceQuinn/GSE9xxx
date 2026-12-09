#ifndef __USER_BUTTON_H
#define __USER_BUTTON_H

enum
{
    BTN_PRESS_DOWN  = 0,
    BTN_PRESS_UP    = 1,
    BTN_PRESS_IDLE  = 2,
};

void btn_thread_entry(void* p);

uint16_t get_btn_sta(void);

#endif
