#ifndef BUTTON_H
#define BUTTON_H
#include "event.h"

/* ------------------ 用户按键引脚 ------------------ */
#define K1_PIN GPIO_PIN_8
#define K2_PIN GPIO_PIN_13
#define K3_PIN GPIO_PIN_0

void buttons_init(void);
// void button_exti_callback(uint16_t GPIO_Pin);

#endif
