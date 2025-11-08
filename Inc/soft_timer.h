#ifndef SOFT_TIMER_H
#define SOFT_TIMER_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_SOFTTIMERS 8

typedef struct {
    bool    used;
    uint32_t expire_ms;
    uint32_t period_ms;
    uint8_t id;
} soft_timer_t;

void soft_timer_init(void);
void soft_timers_check_and_dispatch(void);
int soft_timer_start(uint8_t id, uint32_t delay_ms, uint32_t period_ms);
void soft_timer_stop(uint8_t id);
void fsm_systick_tick(void);

#endif
