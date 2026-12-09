#include "drv_common.h"

#define DBG_TAG "event_deal"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>


//#include <rtthread.h>
//#include <stdio.h>
#include "user_flash.h"
#include "event_deal.h"
#include "stdbool.h"
#include "user_common.h"
#include "user_hw_crc32.h"
#include "user_rtc.h"
#include "user_modbus.h"
#include "user_ex_flash_mgmt.h"
//#include "measurement.h"
//#include "user_setting.h"
//#include "lcd_drv/lcdDriver/UC1698Driver.h"
#include "rng_buf.h"
//#include <relay/relay_cfg.h>
//#include "user_gpio.h"
//#include "record_wave.h"
#include "sys.h"
//#include "types.h"
//
//#define COUNTOF(x)      (sizeof(x)/sizeof(x[0]))
//
//extern uint32_t crc32_calc(uint32_t* pBuffer, uint32_t BufferLength);
//
//extern struct rt_semaphore g_sem_event;
//extern struct rt_mutex g_mtx_post;
//

//struct FaultStatusBits g_fault_status_bits;

struct EventManger
{
    struct EventDetail EvtDetail;
    struct Event current_evt[MAX_EVENT];
    int current_evnt_idx;   // 下一次写入的事件缓冲区序号，写入此序号对应的缓冲区，然后立即加1
    int event_changed;      // 最近有记录变化
    uint32_t detail_flash_addr_A;
    uint32_t event_flash_addr_A;
    uint32_t detail_flash_addr_B;
    uint32_t event_flash_addr_B;
};

struct EventManger Evnts[EVT_CLASS_MAX] =
{
    {
        {0}, {{0}}, 0, 0,
        FAULT_DETAIL_A_ADDR, FAULT_EVENT_A_ADDR,
        FAULT_DETAIL_B_ADDR, FAULT_EVENT_B_ADDR,
    },
    {
        {0},{{0}}, 0, 0,
        SYS_DETAIL_A_ADDR, SYS_EVENT_A_ADDR,
        SYS_DETAIL_B_ADDR, SYS_EVENT_B_ADDR,
    },
};


const struct event_desc_map event_desc[] =
{
{ETP_BURN_TEMP_UP_1_FAIL,           EVT_CLASS_FAULT, 	SIGNAL_BITS1, 	ENABLE,		1, "", "重整器1阶段升温失败" 	},
{ETP_BURN_TEMP_UP_2_FAIL,           EVT_CLASS_FAULT,    SIGNAL_BITS1, 	ENABLE,		1, "", "重整器2阶段升温失败" 	},
{ETP_AIR_PRESSURE_UP_FAIL,          EVT_CLASS_FAULT,    SIGNAL_BITS1, 	ENABLE,		1, "", "启动时氢气气压上升失败" },
{ETP_ELEC_U_UP_FAIL,                EVT_CLASS_FAULT,    SIGNAL_BITS1, 	ENABLE,		1, "", "启动时电堆电压上升失败" },
{ETP_FIRE_STATUS,                   EVT_CLASS_FAULT,    SIGNAL_BITS1, 	ENABLE,		1, "", "点火器工作状态" 		},
{ETP_FIRE_ON_FAIL,                  EVT_CLASS_FAULT,    SIGNAL_BITS1, 	ENABLE,		1, "", "点火失败" 				},
{ETP_REFORMER_H_WARN1,           	EVT_CLASS_FAULT, 	SIGNAL_BITS1,	ENABLE,		1, "", "重整器超温1级告警" 		},
{ETP_REFORMER_H_FAULT2,          	EVT_CLASS_FAULT, 	SIGNAL_BITS1,	ENABLE,		1, "", "重整器超温2级故障" 		},
{ETP_REFORMER_L_WARN1,           	EVT_CLASS_FAULT, 	SIGNAL_BITS1,	ENABLE,		1, "", "重整器低温1级告警" 		},
{ETP_REFORMER_L_FAULT2,          	EVT_CLASS_FAULT, 	SIGNAL_BITS1,	ENABLE,		1, "", "重整器低温2级故障" 		},
{ETP_OXYGEN_FAN_STATUS,          	EVT_CLASS_FAULT, 	SIGNAL_BITS1,	ENABLE,		1, "", "重整器供氧风机状态" 	},
{ETP_INT_TANK_L_WARN1,           	EVT_CLASS_FAULT, 	SIGNAL_BITS1,	ENABLE,		1, "", "内置水箱液位低1级告警" 	},
{ETP_INT_TANK_L_FAULT2,          	EVT_CLASS_FAULT, 	SIGNAL_BITS1,	ENABLE,		1, "", "内置水箱液位低2级故障" 	},
{ETP_PUMP_PRESSURE_WARN1,        	EVT_CLASS_FAULT, 	SIGNAL_BITS1,	ENABLE,		1, "", "液压高1级告警" 			},
{ETP_PUMP_PRESSURE_FAULT2,       	EVT_CLASS_FAULT, 	SIGNAL_BITS1,	ENABLE,		1, "", "液压高2级故障" 			},
{ETP_HYDROGEN_PRESSURE_H_WARN1,  	EVT_CLASS_FAULT, 	SIGNAL_BITS1,	ENABLE,		1, "", "氢气气压高1级告警" 		},

{ETP_HYDROGEN_PRESSURE_H_FAULT2, 	EVT_CLASS_FAULT, 	SIGNAL_BITS2,	ENABLE,		1, "", "氢气气压高2级故障" 		},
{ETP_HYDROGEN_PRESSURE_L_WARN1,  	EVT_CLASS_FAULT, 	SIGNAL_BITS2,	ENABLE,		1, "", "氢气气压低1级告警" 		},
{ETP_HYDROGEN_PRESSURE_L_FAULT2, 	EVT_CLASS_FAULT, 	SIGNAL_BITS2,	ENABLE,		1, "", "氢气气压低2级故障" 		},
{ETP_AIR_ESCAPE,		        	EVT_CLASS_FAULT, 	SIGNAL_BITS2, 	ENABLE,		1, "", "气体泄露" 				},
{ETP_ENGINE_IDLE,               	EVT_CLASS_FAULT, 	SIGNAL_BITS2, 	ENABLE,		1, "", "待机" 					},
{ETP_BURN_REASY,                	EVT_CLASS_FAULT, 	SIGNAL_BITS2, 	ENABLE,		1, "", "加热准备" 				},
{ETP_COLD_BURN,                 	EVT_CLASS_FAULT, 	SIGNAL_BITS2, 	ENABLE,		1, "", "冷加热阶段" 			},
{ETP_ENGINE_START,              	EVT_CLASS_FAULT, 	SIGNAL_BITS2, 	ENABLE,		1, "", "启动" 					},
{ETP_ENGINE_RUNNING,            	EVT_CLASS_FAULT, 	SIGNAL_BITS2, 	ENABLE,		1, "", "运行" 					},
{ETP_WARING,                    	EVT_CLASS_FAULT, 	SIGNAL_BITS2, 	ENABLE,		1, "", "报警" 					},
{ETP_ENGINE_CLOSING,            	EVT_CLASS_FAULT, 	SIGNAL_BITS2, 	ENABLE,		1, "", "关机中" 				},
{ETP_ENGINE_CLOSE,              	EVT_CLASS_FAULT, 	SIGNAL_BITS2, 	ENABLE,		1, "", "关机" 					},
{ETP_ELEC_FAN_STATUS,           	EVT_CLASS_FAULT, 	SIGNAL_BITS2, 	ENABLE,		1, "", "电堆制氧风机状态" 		},
{ETP_ELEC_U_H_WARN1,             	EVT_CLASS_FAULT, 	SIGNAL_BITS2,	ENABLE,		1, "", "电堆电压高1级告警" 	},
{ETP_ELEC_U_H_FAULT2,            	EVT_CLASS_FAULT, 	SIGNAL_BITS2,	ENABLE,		1, "", "电堆电压高2级故障" 	},
{ETP_ELEC_U_L_WARN1,             	EVT_CLASS_FAULT, 	SIGNAL_BITS2,	ENABLE,		1, "", "电堆电压低1级告警" 	},

{ETP_ELEC_U_L_FAULT2,            	EVT_CLASS_FAULT, 	SIGNAL_BITS3,	ENABLE,		1, "", "电堆电压低2级故障" 	},
{ETP_ELEC_TEMP1_H_WARN1,         	EVT_CLASS_FAULT, 	SIGNAL_BITS3,	ENABLE,		1, "", "电堆超温1级告警" 		},
{ETP_ELEC_TEMP1_H_FAULT2,        	EVT_CLASS_FAULT, 	SIGNAL_BITS3,	ENABLE,		1, "", "电堆超温2级故障" 		},

	

{ETP_REBOOT,     					EVT_CLASS_SYS,		SIGNAL_BITS4,	ENABLE,		1, "", "重启"				    },
{ETP_POWER_DOWN, 					EVT_CLASS_SYS,		SIGNAL_BITS4,	ENABLE,		1, "", "掉电"                   },
{ETP_POWER_UP,   					EVT_CLASS_SYS,		SIGNAL_BITS4,	ENABLE,		1, "", "上电"                   },
{ETP_VALUE_CHECK_ERROR,         	EVT_CLASS_SYS,    	SIGNAL_BITS4,	ENABLE,		1, "", "定值校验出错"           },
{ETP_VALUE_RESET,                   EVT_CLASS_SYS,      SIGNAL_BITS4,   ENABLE,     1, "", "定值初始化"              },
{ETP_PARA_CHECK_ERROR,          	EVT_CLASS_SYS,    	SIGNAL_BITS4,	ENABLE,		1, "", "参数校验出错"           },
{ETP_PARA_RESET,                    EVT_CLASS_SYS,      SIGNAL_BITS4,   ENABLE,     1, "", "参数初始化"              },
{ETP_EVENT_CHECK_ERROR,         	EVT_CLASS_SYS,    	SIGNAL_BITS4,	ENABLE,		1, "", "事件校验出错"           },
{ETP_KI1,  		                 	EVT_CLASS_FAULT, 	SIGNAL_BITS5,	ENABLE,		1, "", " 开入1"                 },
{ETP_KI2,  		                 	EVT_CLASS_FAULT, 	SIGNAL_BITS5,	ENABLE,		1, "", " 开入2"                 },
{ETP_KI3,  		                 	EVT_CLASS_FAULT, 	SIGNAL_BITS5,	ENABLE,		1, "", " 开入3"                 },
{ETP_KI4,  		                 	EVT_CLASS_FAULT, 	SIGNAL_BITS5,	ENABLE,		1, "", " 开入4"                 },
{ETP_KO1,  		                 	EVT_CLASS_FAULT, 	SIGNAL_BITS5,	ENABLE,		1, "", " 开出1"                 },
{ETP_KO2,  		                 	EVT_CLASS_FAULT, 	SIGNAL_BITS5,	ENABLE,		1, "", " 开出2"                 },
{ETP_EX_TANK1_LOW,                  EVT_CLASS_FAULT,    SIGNAL_BITS5,   ENABLE,     1, "", "循环水箱液位低"          },
{ETP_EX_TANK2_LOW,                  EVT_CLASS_FAULT,    SIGNAL_BITS5,   ENABLE,     1, "", "生活水箱液位低"          },


{ETP_CH3OH_PARA_CHECK_ERROR,        EVT_CLASS_FAULT,    SIGNAL_BITS5,   ENABLE,     1, "", "CH3OH参数错"          },
{ETP_CH3OH_PARA_VER_ERROR,          EVT_CLASS_FAULT,    SIGNAL_BITS5,   ENABLE,     1, "", "CH3OH版本错"          },
{ETP_CH3OH_PARA_RESTE,              EVT_CLASS_FAULT,    SIGNAL_BITS5,   ENABLE,     1, "", "CH3OH参数复位"        },
};
//事件分类
struct EventManger* getEvntManagerByClass(int evt_class)
{
    return &Evnts[evt_class];
}
//按分类匹配
struct EventManger* getEvntManagerBySubType(int evt_type)
{
    int evt_class = EVT_CLASS_FAULT;
    for(int i=0; i<countof(event_desc); i++)
    {
        if(event_desc[i].evt_type == evt_type)
        {
            evt_class = event_desc[i].evt_class;
            break;
        }
    }

    return getEvntManagerByClass(evt_class);
}

rt_err_t load_from_flash(struct EventManger* eventMan)
{
    rt_err_t rt_err = RT_EOK;
    struct EventDetail detail;
    bool bZoneAOK = false;
    bool bZoneBOK = false;
    uint32_t detail_flash_addr_A = eventMan->detail_flash_addr_A;
    uint32_t event_flash_addr_A  = eventMan->event_flash_addr_A;
    uint32_t detail_flash_addr_B = eventMan->detail_flash_addr_B;
    uint32_t event_flash_addr_B  = eventMan->event_flash_addr_B;

    // 读A区，校验
    flash_read(detail_flash_addr_A, (uint8_t*)&detail,  sizeof(detail));
    flash_read(event_flash_addr_A,  (uint8_t*)eventMan->current_evt, sizeof(eventMan->current_evt));
    uint32_t Acalc_crc32 = crc32_calc((uint32_t*)eventMan->current_evt, (sizeof(eventMan->current_evt)+3)/4);
    if(Acalc_crc32 == detail.crc32)
    {
        rt_memcpy(&eventMan->EvtDetail, &detail, sizeof(eventMan->EvtDetail));
        eventMan->current_evnt_idx = eventMan->EvtDetail.tailIdx;
        bZoneAOK = true;
    }

    // 读B区，校验
    flash_read(detail_flash_addr_B, (uint8_t*)&detail, sizeof(detail));
    flash_read(event_flash_addr_B,  (uint8_t*)eventMan->current_evt, sizeof(eventMan->current_evt));
    uint32_t Bcalc_crc32 = crc32_calc((uint32_t*)eventMan->current_evt, (sizeof(eventMan->current_evt)+3)/4);
    if(Bcalc_crc32 == detail.crc32)
    {
        bZoneBOK = true;
    }

    LOG_D("Flash Event Records");
    if(bZoneAOK && bZoneBOK)
    {
        if(Acalc_crc32 == Bcalc_crc32)
        {
            // A OK, B OK，且相同
            LOG_D("A OK , B OK , A==B");
            rt_err = RT_EOK;
        }
        else
        {
            LOG_W("A OK , B OK , A!=B");
            // A OK, B OK，但不同，以A为准
            flash_read(detail_flash_addr_A, (uint8_t*)&detail,  sizeof(detail));
            flash_read(event_flash_addr_A,  (uint8_t*)eventMan->current_evt, sizeof(eventMan->current_evt));
            flash_write(detail_flash_addr_B, (uint8_t*)&eventMan->EvtDetail, sizeof(eventMan->EvtDetail));
            flash_write(event_flash_addr_B,  (uint8_t*)eventMan->current_evt, sizeof(eventMan->current_evt));
            rt_err = RT_EOK;
        }
    }
    else if(bZoneAOK && !bZoneBOK)
    {
        // A OK, B 不OK，将A区覆盖B区
        LOG_W("A OK , B ERROR");
        flash_read(detail_flash_addr_A, (uint8_t*)&detail,  sizeof(detail));
        flash_read(event_flash_addr_A,  (uint8_t*)eventMan->current_evt, sizeof(eventMan->current_evt));

        flash_write(detail_flash_addr_B, (uint8_t*)&eventMan->EvtDetail, sizeof(eventMan->EvtDetail));
        flash_write(event_flash_addr_B,  (uint8_t*)eventMan->current_evt, sizeof(eventMan->current_evt));
        rt_err = RT_EOK;
    }
    else if(!bZoneAOK && bZoneBOK)
    {
        // A 不OK, B OK，将B区覆盖A区
        LOG_W("A ERROR , B OK");
        flash_read(detail_flash_addr_B, (uint8_t*)&detail,  sizeof(detail));
        flash_read(event_flash_addr_B,  (uint8_t*)eventMan->current_evt, sizeof(eventMan->current_evt));

        flash_write(detail_flash_addr_A, (uint8_t*)&eventMan->EvtDetail, sizeof(eventMan->EvtDetail));
        flash_write(event_flash_addr_A,  (uint8_t*)eventMan->current_evt, sizeof(eventMan->current_evt));
        rt_err = RT_EOK;
    }
    else
    {
        // 两区均不一致,清零
        LOG_E("A ERROR , B ERROR");
        rt_err = RT_ERROR;
        rt_memset(&eventMan->EvtDetail, 0, sizeof(eventMan->EvtDetail));
        rt_memset(eventMan->current_evt, 0, sizeof(eventMan->current_evt));
        eventMan->current_evnt_idx = eventMan->EvtDetail.tailIdx;

        eventMan->EvtDetail.crc32 = crc32_calc((uint32_t*)eventMan->current_evt, (sizeof(eventMan->current_evt)+3)/4);

        flash_write(detail_flash_addr_A, (uint8_t*)&eventMan->EvtDetail, sizeof(eventMan->EvtDetail));
        flash_write(event_flash_addr_A,  (uint8_t*)eventMan->current_evt, sizeof(eventMan->current_evt));

        flash_write(detail_flash_addr_B, (uint8_t*)&eventMan->EvtDetail, sizeof(eventMan->EvtDetail));
        flash_write(event_flash_addr_B,  (uint8_t*)eventMan->current_evt, sizeof(eventMan->current_evt));
    }

    return rt_err;
}

void do_flush(struct EventManger* eventMan)
{
    //计算CRC32
    eventMan->EvtDetail.crc32 = crc32_calc((uint32_t*)eventMan->current_evt, (sizeof(eventMan->current_evt)+3)/4);

    // 存A区数据
    flash_write(eventMan->event_flash_addr_A, (uint8_t*)eventMan->current_evt, sizeof(eventMan->current_evt));
    // 存A区摘要
    flash_write(eventMan->detail_flash_addr_A, (uint8_t*)&eventMan->EvtDetail, sizeof(eventMan->EvtDetail));

    // 存B区数据
    flash_write(eventMan->event_flash_addr_B, (uint8_t*)eventMan->current_evt, sizeof(eventMan->current_evt));
    // 存B区摘要
    flash_write(eventMan->detail_flash_addr_B, (uint8_t*)&eventMan->EvtDetail, sizeof(eventMan->EvtDetail));
}
struct rt_mutex g_mtx_post;                 //事件记录区的内存缓冲区操作锁
void save_events(struct EventManger* eventMan)
{
    rt_mutex_take(&g_mtx_post, RT_WAITING_FOREVER);

    // 无新记录
    if( !eventMan->event_changed )
    {
        rt_mutex_release(&g_mtx_post);
        return;
    }

    eventMan->event_changed = 0;
    do_flush(eventMan);

    rt_mutex_release(&g_mtx_post);
}

void flush_event()
{
    rt_sem_release(&g_sem_event);
}

uint32_t g_event_idx = 0;
uint32_t set_all_event_idx(void)
{
    return g_event_idx++;
}

void ClearEvent(struct EventManger* eventMan)
{
    rt_mutex_take(&g_mtx_post, RT_WAITING_FOREVER);
    rt_memset(&eventMan->current_evt, 0, sizeof(eventMan->current_evt));
    rt_memset(&eventMan->EvtDetail, 0, sizeof(eventMan->EvtDetail));
    eventMan->current_evnt_idx = 0;
    eventMan->event_changed = 1;
    rt_mutex_release(&g_mtx_post);
    flush_event(eventMan);
}

static void show_evt_act_val(EVT_ACT_VAL *act_vals)
{
    if(RT_NULL != act_vals)
    {
//        LOG_I("phase:%d", act_vals->phase);
        LOG_I("V1   :%d", act_vals->act_v1);
        LOG_I("V2   :%d", act_vals->act_v2);
        LOG_I("V3   :%d", act_vals->act_v3);
//        LOG_I("ia   :%d", act_vals->act_v_ia);
//        LOG_I("ib   :%d", act_vals->act_v_ib);
//        LOG_I("ic   :%d", act_vals->act_v_ic);
//        LOG_I("3i0  :%d", act_vals->act_v_3i0);
    }
    else
    {
        LOG_I("phase:%d", 0);
        LOG_I("ua   :%d", 0);
        LOG_I("ub   :%d", 0);
        LOG_I("uc   :%d", 0);
        LOG_I("ia   :%d", 0);
        LOG_I("ib   :%d", 0);
        LOG_I("ic   :%d", 0);
        LOG_I("3i0  :%d", 0);
    }
}

static void post_rng_event(uint16_t evtType, uint8_t val, char save_immediately, time_t now, uint16_t ms, EVT_ACT_VAL *act_vals)
{
    uint16_t modbus_idx = 0;
    // 事件触发打印到串口上“中文”
    uint8_t i = 0;
    for( ;i<ETP_MAX; i++)
    {
        if(evtType == event_desc[i].evt_type)
        {
            modbus_idx = event_desc[i].modbus_idx;
            LOG_I("%s, Val:%d", event_desc[i].evt_desc, val);
            show_evt_act_val(act_vals);
            break;
        }
    }
    rt_mutex_take(&g_mtx_post, RT_WAITING_FOREVER);

    struct EventManger* eventMan = getEvntManagerBySubType(evtType);

    struct Event* pEvt = &eventMan->current_evt[eventMan->current_evnt_idx];
    rt_memset(pEvt, 0, sizeof(struct Event));
    pEvt->flg = EVENT_FLAG_VALID;
    pEvt->event_type = evtType;
    pEvt->modbus_idx = modbus_idx;
    pEvt->val = val;
    pEvt->times = now;
    pEvt->ms = ms;
    pEvt->event_idx = eventMan->current_evnt_idx;

    if(event_desc[i].save_act_val_flg == ENABLE)
    {   /* 存当前的测量值 */
        if(RT_NULL != act_vals)
        {
            rt_memcpy(&pEvt->act_val_str.act_v1, act_vals, sizeof(struct act_val));
        }
        else
        {
            rt_memset(&pEvt->act_val_str.act_v1, 0, sizeof(struct act_val));
        }
    }

    //pEvt->event_idx = get_all_event_idx();
    eventMan->current_evnt_idx = (eventMan->current_evnt_idx+1)%MAX_EVENT;

    if(eventMan->EvtDetail.eventCnt == MAX_EVENT)
    {
        eventMan->EvtDetail.headIdx = (eventMan->EvtDetail.headIdx+1)%MAX_EVENT;
        eventMan->EvtDetail.tailIdx = (eventMan->EvtDetail.tailIdx+1)%MAX_EVENT;
    }
    else
    {
        eventMan->EvtDetail.tailIdx = (eventMan->EvtDetail.tailIdx+1)%MAX_EVENT;
        eventMan->EvtDetail.eventCnt++;
    }

    eventMan->event_changed = 1;
    rt_mutex_release(&g_mtx_post);

    if(save_immediately)
    {
        flush_event(eventMan);
    }
    set_all_event_idx();
}

void post_event(uint16_t evtType, uint8_t val, char save_immediately, EVT_ACT_VAL *act_vals)
{
    time_t now = time(NULL);
    post_rng_event(evtType, val, save_immediately, now, get_rtc_ms(), act_vals);
}

/* 事件缓冲区，用于不能立即存储事件 */
#define MAX_RNG_EVENT     20
RngEventTypeDef RngEventStructs[MAX_RNG_EVENT];

struct rng_buf rng_event;
int rng_event_init(void)
{
    if(rt_sem_init(&g_sem_event, "sem_event", 0, RT_IPC_FLAG_FIFO) != RT_EOK)
    {
        LOG_E("creat sem_event sem failed!!!!!");
    }

    if(rt_mutex_init(&g_mtx_post, "mtx_post",   RT_IPC_FLAG_FIFO) != RT_EOK)
    {
        LOG_E("creat mtx_post failed!!!!!");
    }

    RngBufInit(&rng_event, RngEventStructs, sizeof(RngEventStructs), RNG_BUF_MODE_SINGLE);
    return RT_EOK;
}

/* 从转存缓冲区写入事件 */
int read_cache_event(void)
{
    RngEventTypeDef *RngEventStruct = RT_NULL;
    while(RngBufDataSize(&rng_event) >= sizeof(RngEventTypeDef))
    {
        RngEventStruct = (RngEventTypeDef *)RngBufReadPtrGet(&rng_event);

        post_rng_event(RngEventStruct->evtType, RngEventStruct->val, 0, RngEventStruct->now, RngEventStruct->ms, &RngEventStruct->act_vals);

        RngBufReadPtrAhead(&rng_event, sizeof(RngEventTypeDef));
    }

    return RT_EOK;
}

int post_cache_event(uint16_t evtType, uint8_t val, EVT_ACT_VAL *act_vals)
{
    RngEventTypeDef RngEventStruct = {0};
    RngEventStruct.now = time(NULL);
    RngEventStruct.ms = get_rtc_ms();
    RngEventStruct.evtType = evtType;
    RngEventStruct.val = val;
    if(RT_NULL != act_vals)
    {
//        RngEventStruct.act_vals.phase = act_vals->phase;
        RngEventStruct.act_vals.act_v1 = act_vals->act_v1;
        RngEventStruct.act_vals.act_v2 = act_vals->act_v2;
        RngEventStruct.act_vals.act_v3 = act_vals->act_v3;

//        RngEventStruct.act_vals.act_v_ia = act_vals->act_v_ia;
//        RngEventStruct.act_vals.act_v_ib = act_vals->act_v_ib;
//        RngEventStruct.act_vals.act_v_ic = act_vals->act_v_ic;
//        RngEventStruct.act_vals.act_v_3i0 = act_vals->act_v_3i0;
    }

    RngBufWrite(&rng_event, &RngEventStruct, sizeof(RngEventTypeDef));
    return RT_EOK;
}


struct rt_semaphore g_sem_event;            //记录写flash信号量
void event_deal_loop(void *parameter)
{
    // 从flash加载初始化
    for(uint8_t evt_class=EVT_CLASS_FAULT; evt_class<EVT_CLASS_MAX; evt_class++)
    {
        load_from_flash(getEvntManagerByClass(evt_class));
    }

    post_cache_event(ETP_POWER_UP, SET, RT_NULL);
    DeviceStatusStruct.device_status_powerup = SET;
    while(1)
    {
        // 只在特殊情况下才需要保存, 掉电时、或定时时间超时
        rt_sem_take(&g_sem_event, RT_TICK_PER_SECOND*5);
        read_cache_event();
        for(uint8_t evt_class=EVT_CLASS_FAULT; evt_class<EVT_CLASS_MAX; evt_class++)
        {
            save_events(getEvntManagerByClass(evt_class));
        }
    }
}

//int get_next_event_idx(int evt_class, int cur_idx)
//{
//    struct EventManger* eventMan = getEvntManagerByClass(evt_class);
//    if(cur_idx == -1)
//        cur_idx = eventMan->EvtDetail.tailIdx;
//    int i = (cur_idx)%MAX_EVENT;
//    for(int n=i+1; n<MAX_EVENT+i; n++)
//    {
//        if(eventMan->current_evt[n%MAX_EVENT].flg & EVENT_FLAG_VALID)
//        {
//            return n%MAX_EVENT;
//        }
//    }
//    return i;
//}

/* 根据当前事件下标获取旧一个事件 */
int get_prev_event_idx(int evt_class, int cur_idx)
{
    struct EventManger* eventMan = getEvntManagerByClass(evt_class);
    if(cur_idx == -1)
        cur_idx = eventMan->EvtDetail.tailIdx;
    int i = (cur_idx)%MAX_EVENT;
    for(int n=MAX_EVENT-1+i; n>=i; n--)
    {
        if(eventMan->current_evt[n%MAX_EVENT].flg & EVENT_FLAG_VALID)
        {
            return n%MAX_EVENT;
        }
    }
    return i;
}

/* 获取第n个事件，注：n=1为第一个(最新)事件 */
struct Event get_n_event(int evt_class, int n)
{
    struct EventManger* eventMan = getEvntManagerByClass(evt_class);

    struct Event events = {0};
    if(n > eventMan->EvtDetail.eventCnt)
    {
        return events;
    }

    uint16_t n_idx = (eventMan->EvtDetail.tailIdx+MAX_EVENT-n)%MAX_EVENT;   //第n个事件下标
    if(eventMan->current_evt[n_idx].flg & EVENT_FLAG_VALID)
    {
        rt_memcpy(&events, &eventMan->current_evt[n_idx], sizeof(struct Event));
    }

    return events;
}

///* 事件相对标号 */
//uint8_t get_relatively_event_idx(int evt_class, int cur_idx)
//{
//    uint8_t display_idx = 0;
//    if(get_prev_event_idx(evt_class, -1) >= cur_idx)
//    {
//        display_idx = get_prev_event_idx(evt_class, -1) - cur_idx + 1;
//    }
//    else
//    {
//        display_idx = MAX_EVENT - (cur_idx - get_prev_event_idx(evt_class, -1))+1;
//    }
//
//    return display_idx;
//}
//
/* 获取事件个数 */
uint16_t get_event_num(int evt_class)
{
    struct EventManger* eventMan = getEvntManagerByClass(evt_class);
    return eventMan->EvtDetail.eventCnt;
}

struct Event* get_event(int evt_class, int event_page_idx)
{
    if(event_page_idx>= MAX_EVENT)
        event_page_idx = 0;
    struct EventManger* eventMan = getEvntManagerByClass(evt_class);
    return &eventMan->current_evt[event_page_idx];
}

const char* eventDesc(uint16_t evt_type)
{
    for(int i=0; i<countof(event_desc); i++)
    {
        if(event_desc[i].evt_type == evt_type)
            return event_desc[i].evt_desc;
    }
    //rt_kprintf("can not find event, event_type = %d\n\n", evt_type);
    return "UNKOWN";
}

//struct event_desc_map* get_event_desc(uint16_t evt_type)
//{
//    for(int i=0; i<COUNTOF(event_desc); i++)
//    {
//        if(event_desc[i].evt_type == evt_type)
//            return &event_desc[i];
//    }
//}

const char* eventact(uint8_t val)
{
    if(0 == val)
        return "复归/分";
    else
        return "动作/合";
}

void ShowEvent(struct EventManger* eventMan)
{
    for(int n=0; n<MAX_EVENT; n++)
    {
        int i = (eventMan->current_evnt_idx+MAX_EVENT-n)%MAX_EVENT;
        if(eventMan->current_evt[i].flg & EVENT_FLAG_VALID)
        {
            struct Event* pEvt = &eventMan->current_evt[i];
            struct tm t;
            localtime_r(&pEvt->times, &t);
            rt_kprintf("[%3d] %d-%02d-%02d %02d:%02d:%02d.%03d : <%s> \t%s\n",
                    n, t.tm_year - 100, t.tm_mon+1, t.tm_mday,
                    t.tm_hour, t.tm_min, t.tm_sec,
                    pEvt->ms, eventDesc(pEvt->event_type), eventact(pEvt->val));
        }
    }
}

void ShowEvents()
{
//    rt_kprintf("New event cnt = %d\n", get_all_event_idx);
//    rt_kprintf("To ModBus New event cnt = %d\n", usSRegHoldBuf[EVENT_RCD]);
    rt_kprintf("[EVENT_CNT]\tEVENT_TIME:   EVENT_TYPE\t<EVENT_TYPE_NAME>\n");
    rt_kprintf("EVT_CLASS_KI:\n");
    ShowEvent(getEvntManagerByClass(EVT_CLASS_FAULT));
    rt_kprintf("EVT_CLASS_SYS:\n");
    ShowEvent(getEvntManagerByClass(EVT_CLASS_SYS));
//    rt_kprintf("EVT_CLASS_RELAY:\n");
//    ShowEvent(getEvntManagerByClass(EVT_CLASS_RELAY));
//    rt_kprintf("EVT_CLASS_FAULT:\n");
//    ShowEvent(getEvntManagerByClass(EVT_CLASS_FAULT));
}
MSH_CMD_EXPORT(ShowEvents, ShowEvents);

void show_event(int argc, char **argv)
{
    if(1 == argc)
    {
        LOG_E("use 'show_event ki' or 'show_event ko' or 'show_event relay' or 'show_event fault'");
    }
    else if(2 == argc)
    {
        if(0 == rt_memcmp("ki", argv[1], rt_strlen("ki")))
        {
            rt_kprintf("EVT_CLASS_KI:\n");
            ShowEvent(getEvntManagerByClass(EVT_CLASS_FAULT));
        }
//        else if (0 == rt_memcmp("ko", argv[1], rt_strlen("ko")))
//        {
//            rt_kprintf("EVT_CLASS_KO:\n");
//            ShowEvent(getEvntManagerByClass(EVT_CLASS_KO));
//        }
//        else if (0 == rt_memcmp("relay", argv[1], rt_strlen("relay")))
//        {
//            rt_kprintf("EVT_CLASS_RELAY:\n");
//            ShowEvent(getEvntManagerByClass(EVT_CLASS_RELAY));
//        }
//        else if (0 == rt_memcmp("fault", argv[1], rt_strlen("fault")))
//        {
//            rt_kprintf("EVT_CLASS_FAULT:\n");
//            ShowEvent(getEvntManagerByClass(EVT_CLASS_FAULT));
//        }
        else
        {
            LOG_E("use 'show_event ki' or 'show_event ko' or 'show_event relay' or 'show_event fault'");
        }
    }
    else
    {
        LOG_E("use 'show_event ki' or 'show_event ko' or 'show_event relay' or 'show_event fault'");
    }
}
MSH_CMD_EXPORT(show_event, show_event);

void ClearAllEvents(void)
{
    struct EventManger* eventMan = RT_NULL;
    for(uint8_t evt_class=EVT_CLASS_FAULT; evt_class<EVT_CLASS_MAX; evt_class++)
    {
        eventMan = getEvntManagerByClass(evt_class);
        ClearEvent(eventMan);
    }
}
MSH_CMD_EXPORT(ClearAllEvents, ClearAllEvents);

void clear_event_by_class(uint8_t evt_class)
{
    if(EVT_CLASS_MAX == evt_class)
    {
        ClearAllEvents();
    }
    else
    {
        ClearEvent(getEvntManagerByClass(evt_class));
    }
    return ;
}

/* 存入指定事件类到缓冲区 */
void send_event_by_idx(void *arr, uint16_t event_class)
{
    /* 获取当前最新事件 */
    int8_t class_idx = -1;
    class_idx = get_prev_event_idx(event_class, class_idx);
    /* 获取总事件个数 */
    uint16_t evt_num = get_event_num(event_class);

    UpEventTypeDef *UpEvent = (UpEventTypeDef *)arr;

    for(uint16_t i=0; i<MAX_EVENT; i++)
    {
        if(i < evt_num)
        {
            /* 获取事件结构体 */
            struct Event* pEvt = get_event(event_class, class_idx);

            UpEvent[i].event_id = (pEvt->modbus_idx) | (pEvt->val << 15);
            UpEvent[i].time = pEvt->times;
            UpEvent[i].time_ms = pEvt->ms;

            class_idx = get_prev_event_idx(event_class, class_idx);
        }
        else
        {
            UpEvent[i].event_id = 0;
            UpEvent[i].time = 0;
            UpEvent[i].time_ms = 0;
        }
    }
}

