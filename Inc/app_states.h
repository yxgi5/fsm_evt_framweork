#ifndef APP_STATES_H
#define APP_STATES_H
#include "event.h"
#include <stdbool.h>

bool state_idle(const event_t *e);
// bool state_blink(const event_t *e);
bool state_led1(const event_t *e);
bool state_led2(const event_t *e);
bool state_led3(const event_t *e);

// 定义 FSM 业务 LED ID
// #define ST_IDLE_ID 0
// #define ST_BLINK_ID 1
// enum { ST_IDLE_ID = 0, ST_BLINK_ID = 1 };
enum {
    ST_IDLE = 0,
    ST_LED1,
    ST_LED2,
    ST_LED3
};


#endif
