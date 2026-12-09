/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-18     IP155       the first version
 */
#ifndef APPLICATIONS_EVENT_DEAL_H_
#define APPLICATIONS_EVENT_DEAL_H_

#include <time.h>

#define MAX_EVENT               100

#pragma pack(1) //一字节对齐

/* 事件表 */
struct event_desc_map
{
    uint16_t evt_type;          //事件类型
    uint16_t evt_class;         //事件分类
    uint16_t modbus_idx;        //遥测值
    uint16_t save_act_val_flg;  //要不要保存动作值
    uint16_t act_val_num;       //保存几个动作值
    uint8_t  symbol_type[4];    //显示屏显示的符号
    const char* evt_desc;

};

typedef struct
{
    uint16_t event_id;
    uint32_t time;
    uint16_t time_ms;
}UpEventTypeDef;





#define EVENT_FLAG_VALID        0x1
typedef struct act_val
{
    uint16_t act_v1;
    uint16_t act_v2;
    uint16_t act_v3;
}EVT_ACT_VAL;
// 事件记录
typedef struct Event // 28字节
{
    uint8_t  flg;           //事件是否有效
    uint8_t  event_type;    //事件类型
    uint16_t event_idx;     //事件序号
    time_t   times;         //事件触发时间
    uint16_t ms;            //事件触发时间-ms
    uint16_t modbus_idx;    //遥测点号
    uint16_t val;               //动作值
    EVT_ACT_VAL act_val_str; //动作测量值
}_Event;
#define EVENT_RCD_SIZE      28


/* 事件分类 */
enum
{
    EVT_CLASS_FAULT,        // 故障告警类事件
    EVT_CLASS_SYS,          // 系统类事件
//    EVT_CLASS_KO,       // 开关动作事项：开出分合
//    EVT_CLASS_RELAY,    // 保护事件
//    EVT_CLASS_FAULT,    // 故障事件
    EVT_CLASS_MAX,
};

// 环形记录区中的记录摘要
struct EventDetail
{
    uint16_t eventCnt;  // flash中一共有多少条记录
    uint16_t eventSize; // 单条记录的大小
    uint16_t headIdx;   // flash记录中，第一条记录的启动偏移
    uint16_t tailIdx;   // flash记录中，最后一条记录的启动偏移
    uint32_t crc32;     // 记录区的CRC32值
};

enum EVENT_TYPE_2
{
    ETP_BURN_TEMP_UP_1_FAIL,        // 重整器1阶段升温失败
    ETP_BURN_TEMP_UP_2_FAIL,        // 重整器2阶段升温失败
    ETP_AIR_PRESSURE_UP_FAIL,       // 启动时氢气气压上升失败
    ETP_ELEC_U_UP_FAIL,             // 启动时电堆电压上升失败
    ETP_FIRE_STATUS,                // 点火器工作状态
    ETP_FIRE_ON_FAIL,               // 点火失败

    ETP_REFORMER_H_WARN1,           // 重整器超温1级告警
    ETP_REFORMER_H_FAULT2,          // 重整器超温2级故障
    ETP_REFORMER_L_WARN1,           // 重整器低温1级告警
    ETP_REFORMER_L_FAULT2,          // 重整器低温2级故障

    ETP_OXYGEN_FAN_STATUS,          // 重整器供氧风机状态

    ETP_INT_TANK_L_WARN1,           // 内置水箱液位低1级告警
    ETP_INT_TANK_L_FAULT2,          // 内置水箱液位低2级故障

    ETP_PUMP_PRESSURE_WARN1,        // 液压高1级告警
    ETP_PUMP_PRESSURE_FAULT2,       // 液压高2级故障

    ETP_HYDROGEN_PRESSURE_H_WARN1,  // 氢气气压高1级告警
    ETP_HYDROGEN_PRESSURE_H_FAULT2, // 氢气气压高2级故障

    ETP_HYDROGEN_PRESSURE_L_WARN1,  // 氢气气压低1级告警
    ETP_HYDROGEN_PRESSURE_L_FAULT2, // 氢气气压低2级故障

    ETP_AIR_ESCAPE,                 // 气体泄露
    ETP_ENGINE_IDLE,                // 待机
    ETP_BURN_REASY,                 // 加热准备
    ETP_COLD_BURN,                  // 冷加热阶段
    ETP_ENGINE_START,               // 启动
    ETP_ENGINE_RUNNING,             // 运行
    ETP_WARING,                     // 报警
    ETP_ENGINE_CLOSING,             // 关机中
    ETP_ENGINE_CLOSE,               // 关机
    ETP_ELEC_FAN_STATUS,            // 电堆制氧风机状态


    ETP_ELEC_U_H_WARN1,             // 电堆电压高1级告警
    ETP_ELEC_U_H_FAULT2,            // 电堆电压高2级故障

    ETP_ELEC_U_L_WARN1,             // 电堆电压低1级告警
    ETP_ELEC_U_L_FAULT2,            // 电堆电压低2级故障

    ETP_ELEC_TEMP1_H_WARN1,         // 电堆超温1级告警
    ETP_ELEC_TEMP1_H_FAULT2,        // 电堆超温2级故障

    ETP_REBOOT,                     // 重启
    ETP_POWER_DOWN,                 // 掉电
    ETP_POWER_UP,                   // 上电
    ETP_VALUE_CHECK_ERROR,          // 定值校验出错
    ETP_VALUE_RESET,                // 定值初始化
    ETP_PARA_CHECK_ERROR,           // 参数校验出错
    ETP_PARA_RESET,                 // 参数初始化
    ETP_EVENT_CHECK_ERROR,          // 事件校验出错
    ETP_KI1,                        //  开入1
    ETP_KI2,                        //  开入2
    ETP_KI3,                        //  开入3
    ETP_KI4,                        //  开入4
    ETP_KO1,                        //  开出1
    ETP_KO2,                        //  开出2
    ETP_EX_TANK1_LOW,               // 循环水箱液位低
    ETP_EX_TANK2_LOW,               // 循环水箱液位低

    ETP_CH3OH_PARA_CHECK_ERROR,     // CH3OH参数错
    ETP_CH3OH_PARA_VER_ERROR,       // CH3OH版本错
    ETP_CH3OH_PARA_RESTE,           // CH3OH参数复位

    ETP_MAX,
};

//struct FaultStatus  // 故障状态
//{
//    uint8_t U_OUT_PHASE_FLAG        ;           //电压缺相
//    uint8_t LOST_PHASE              ;           //失压
//    uint8_t U_ORDER_FLAG            ;           //电压相序错
//    uint8_t NEUTRAL_LINE_FAULT_FLAG ;           //断零
//    uint8_t residual_current_flag   ;           //接地（剩余电流）保护
//    uint8_t over_voltage_flag       ;           //过压保护
//    uint8_t under_voltage_flag      ;           //欠压保护
//    uint8_t FREQ_OVER_FLAG_UP       ;           //频率越限：越上限
//    uint8_t FREQ_OVER_FLAG_DOWN     ;           //频率越限：越下限
//    uint8_t OVERLOAD_FLAG           ;           //过载
//    uint8_t SHORT_CIRCUIT_FLAG      ;           //短路
//    uint8_t quickbreak_current_flag ;           //速断电流保护
//    uint8_t limited_t_quickbreak_current_flag;  //限时速断电流保护
//    uint8_t overcurrent_flag        ;           //过流
//    uint8_t zero_sequence_current_flag      ;   //零序过流保护
//    uint8_t LINE_VOLTAGE_SYMMETRY;              //线电压对称判断
//    uint8_t CT_POLOARITY_FLAG;                  // CT极性异常
//};



//extern struct FaultStatus g_fault_status;
//extern struct FaultStatusBits g_fault_status_bits;
extern struct rt_semaphore g_sem_event;     //记录写flash信号量
extern struct rt_mutex g_mtx_post;                 //事件记录区的内存缓冲区操作锁
//
//#define TO_MODBUS_MAX_EVENT_NUM     20

typedef struct
{
    time_t   now;
    uint16_t ms;
    uint16_t evtType;
    uint16_t val;
    EVT_ACT_VAL act_vals;
}RngEventTypeDef;

//#pragma pack(1) //一字节对齐
//
//typedef struct
//{
//    uint16_t event_id;
//    uint32_t time;
//    uint16_t time_ms;
//}UpEventTypeDef;
//
#pragma pack()
//
//extern struct rng_buf rng_event;

int rng_event_init(void);

//// 立即将记录写入flash
//void flush_event();
//const char* eventDesc(uint16_t evt_type);
//
void post_event(uint16_t evtType, uint8_t val, char save_immediately, EVT_ACT_VAL *act_vals);
int post_cache_event(uint16_t evtType, uint8_t val, EVT_ACT_VAL *act_vals);
int read_cache_event(void);

void event_deal_loop();

//int get_next_event_idx(int evt_class, int cur_idx);
//int get_prev_event_idx(int evt_class, int cur_idx);
//uint8_t get_relatively_event_idx(int evt_class, int cur_idx);//相对序号
//uint16_t get_event_num(int evt_class);
//struct Event* get_event(int evt_class, int event_idx);

void send_event_by_idx(void *arr, uint16_t event_class);


struct Event get_n_event(int evt_class, int n);


void ClearAllEvents(void);
/* 根据事件类型清除指定事件 */
void clear_event_by_class(uint8_t evt_class);

#endif /* APPLICATIONS_EVENT_DEAL_H_ */
