#ifndef LED_H
#define LED_H
#include "main.h"
#include <stdint.h>

void heartbeat_led_toggle(void);
void fsm_led_on(uint8_t led_id);
void fsm_led_off(uint8_t led_id);
void fsm_led_toggle(uint8_t led_id);

#endif
