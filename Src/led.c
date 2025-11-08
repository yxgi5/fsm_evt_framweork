#include "led.h"
#include "stm32f1xx_hal.h"

/* ------------------ 用户 LED 引脚 ------------------ */
typedef struct {
    GPIO_TypeDef* port;
    uint16_t pin;
} led_hw_t;

/* LED 映射：低电平亮 */
static const led_hw_t user_leds[4] = {
    {GPIOF, GPIO_PIN_6}, // LED1 心跳
    {GPIOF, GPIO_PIN_9}, // LED2 FSM
    {GPIOF, GPIO_PIN_7}, // LED3 扩展
    {GPIOF, GPIO_PIN_8}, // LED4 扩展
};

#define HEARTBEAT_LED_INDEX 0
#define FSM_LED_INDEX       1

void heartbeat_led_toggle(void){
    HAL_GPIO_TogglePin(user_leds[HEARTBEAT_LED_INDEX].port, user_leds[HEARTBEAT_LED_INDEX].pin);
}


// void fsm_led_on(uint8_t id){
//     switch(id){
//         case 0: HAL_GPIO_WritePin(GPIOF, GPIO_PIN_6, GPIO_PIN_RESET); break;
//         case 1: HAL_GPIO_WritePin(GPIOF, GPIO_PIN_7, GPIO_PIN_RESET); break;
//         case 2: HAL_GPIO_WritePin(GPIOF, GPIO_PIN_8, GPIO_PIN_RESET); break;
//         case 3: HAL_GPIO_WritePin(GPIOF, GPIO_PIN_9, GPIO_PIN_RESET); break;
//     }
// }
// void fsm_led_off(uint8_t id){
//     switch(id){
//         case 0: HAL_GPIO_WritePin(GPIOF, GPIO_PIN_6, GPIO_PIN_SET); break;
//         case 1: HAL_GPIO_WritePin(GPIOF, GPIO_PIN_7, GPIO_PIN_SET); break;
//         case 2: HAL_GPIO_WritePin(GPIOF, GPIO_PIN_8, GPIO_PIN_SET); break;
//         case 3: HAL_GPIO_WritePin(GPIOF, GPIO_PIN_9, GPIO_PIN_SET); break;
//     }
// }
// void fsm_led_toggle(uint8_t id){
//     switch(id){
//         case 0: HAL_GPIO_TogglePin(GPIOF, GPIO_PIN_6); break;
//         case 1: HAL_GPIO_TogglePin(GPIOF, GPIO_PIN_7); break;
//         case 2: HAL_GPIO_TogglePin(GPIOF, GPIO_PIN_8); break;
//         case 3: HAL_GPIO_TogglePin(GPIOF, GPIO_PIN_9); break;
//     }
// }

void fsm_led_on(uint8_t led_id){
    if(led_id<4) HAL_GPIO_WritePin(user_leds[led_id].port,user_leds[led_id].pin,GPIO_PIN_RESET);
}
void fsm_led_off(uint8_t led_id){
    if(led_id<4) HAL_GPIO_WritePin(user_leds[led_id].port,user_leds[led_id].pin,GPIO_PIN_SET);
}
void fsm_led_toggle(uint8_t led_id){
    if(led_id<4) HAL_GPIO_TogglePin(user_leds[led_id].port,user_leds[led_id].pin);
}
