#ifndef MX_INIT_H
#define MX_INIT_H

#include "stm32f1xx_hal.h"

/* MCU 硬件初始化函数 */
void SystemClock_Config(void);
void MX_GPIO_Init(void);

#endif /* MX_INIT_H */
