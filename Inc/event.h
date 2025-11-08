#ifndef EVENT_H
#define EVENT_H

#include <stdint.h>
#include <stdbool.h>

// #define EVENT_QUEUE_SIZE 16

/* 事件类型 */
typedef enum {
    EVT_NONE = 0,
    EVT_BTN_PRESS,
    EVT_BTN_RELEASE,
    EVT_TIMEOUT,
    EVT_UART_RX,
    EVT_CUSTOM
} event_id_t;

/* 事件结构 */
typedef struct {
    event_id_t id;
    uint32_t param; // 可选参数
} event_t;

// 事件队列接口
bool evt_push(const event_t *e);
bool evt_pop(event_t *e);

#endif
