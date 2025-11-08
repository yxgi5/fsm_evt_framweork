#include "soft_timer.h"
#include "event.h"
#include <string.h>

static soft_timer_t soft_timers[MAX_SOFTTIMERS];
static volatile uint32_t sys_ms = 0;

void soft_timer_init(void){
    memset(soft_timers, 0, sizeof(soft_timers));
}

void fsm_systick_tick(void){
    sys_ms++;
}

void soft_timers_check_and_dispatch(void){
    for(int i=0;i<MAX_SOFTTIMERS;i++){
        if(soft_timers[i].used){
            if((int32_t)(sys_ms - soft_timers[i].expire_ms) >= 0){
                // 生成 EVT_TIMEOUT 事件
                event_t e = { .id = EVT_TIMEOUT, .param = soft_timers[i].id };
                evt_push(&e);
                if(soft_timers[i].period_ms)
                {
                    // 循环定时器
                    soft_timers[i].expire_ms = sys_ms + soft_timers[i].period_ms;
                }
                else
                {
                    // 单次定时器
                    soft_timers[i].used = false;
                }
            }
        }
    }
}

int soft_timer_start(uint8_t id, uint32_t delay_ms, uint32_t period_ms){
//     for(int i=0;i<MAX_SOFTTIMERS;i++){
//         if(!soft_timers[i].used){
//             soft_timers[i].used = true;
//             soft_timers[i].id = id;
//             soft_timers[i].expire_ms = sys_ms + delay_ms;
//             soft_timers[i].period_ms = period_ms;
//             return i;
//         }
//     }
//     return -1;
// }
// static int soft_timer_start(uint8_t id, uint32_t delay_ms, uint32_t period_ms){
    // 先查找已有定时器，覆盖
    for(int i=0;i<MAX_SOFTTIMERS;i++){
        if(soft_timers[i].used && soft_timers[i].id == id){
            soft_timers[i].expire_ms = sys_ms + delay_ms;
            soft_timers[i].period_ms = period_ms;
            return i;
        }
    }
    // 没有找到，找空闲槽
    for(int i=0;i<MAX_SOFTTIMERS;i++){
        if(!soft_timers[i].used){
            soft_timers[i].used = true;
            soft_timers[i].id = id;
            soft_timers[i].period_ms = period_ms;
            soft_timers[i].expire_ms = sys_ms + delay_ms;
            return i;
        }
    }
    return -1;
}


void soft_timer_stop(uint8_t id){
    for(int i=0;i<MAX_SOFTTIMERS;i++){
        if(soft_timers[i].used && soft_timers[i].id==id)
            soft_timers[i].used = false;
    }
}
