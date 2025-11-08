#include "error.h"
#include "stm32f1xx_hal.h"

void Error_Handler(void){
    __disable_irq();
    while(1){
        // 可添加 LED 闪烁提示
    }
}
