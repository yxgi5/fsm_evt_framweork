#include "event.h"
#include "stm32f1xx_hal.h"

#define EVENT_QUEUE_SIZE 16

static event_t evt_queue[EVENT_QUEUE_SIZE];
static volatile uint8_t evt_head = 0;
static volatile uint8_t evt_tail = 0;

static inline bool evt_queue_is_empty(void){ return evt_head == evt_tail; }
static inline bool evt_queue_is_full(void){ return ((evt_tail + 1) % EVENT_QUEUE_SIZE) == evt_head; }

bool evt_push(const event_t *e){
    __disable_irq();
    if(evt_queue_is_full()){
        __enable_irq();
        return false;
    }
    evt_queue[evt_tail] = *e;
    evt_tail = (evt_tail+1)%EVENT_QUEUE_SIZE;
    __enable_irq();
    return true;
}

bool evt_pop(event_t *e){
    if(evt_queue_is_empty()) return false;
    *e = evt_queue[evt_head];
    evt_head = (evt_head+1)%EVENT_QUEUE_SIZE;
    return true;
}
