#include "button.h"
#include "event.h"
#include "main.h"
#include "stm32f1xx_hal.h"

/* 
 * 初始化按键外部中断
 * 按键 K1 -> PG8, K2 -> PC13, K3 -> PA0
 * 中断下降沿触发，简易去抖处理在事件处理层
 */
void buttons_init(void){
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* K1 PG8 */
    __HAL_RCC_GPIOG_CLK_ENABLE();
    GPIO_InitStruct.Pin = K1_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);
    HAL_NVIC_SetPriority(EXTI9_5_IRQn, 2, 0);
    HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

    /* K2 PC13 */
    __HAL_RCC_GPIOC_CLK_ENABLE();
    GPIO_InitStruct.Pin = K2_PIN;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
    HAL_NVIC_SetPriority(EXTI15_10_IRQn, 2, 0);
    HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

    /* K3 PA0 */
    __HAL_RCC_GPIOA_CLK_ENABLE();
    GPIO_InitStruct.Pin = K3_PIN;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    HAL_NVIC_SetPriority(EXTI0_IRQn, 2, 0);
    HAL_NVIC_EnableIRQ(EXTI0_IRQn);
}

/*
 * EXTI 按键中断回调
 * 只推送 EVT_BTN_PRESS 事件到事件队列
 * 由 FSM 或应用层决定如何处理
 */
// void button_exti_callback(uint16_t GPIO_Pin){
//     event_t e;
//     e.param = 0;

//     if(GPIO_Pin == K1_PIN || GPIO_Pin == K2_PIN || GPIO_Pin == K3_PIN){
//         e.id = EVT_BTN_PRESS;
//         evt_push(&e);
//     }
// }

// void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
// {
//     switch(GPIO_Pin)
//     {
//         case GPIO_PIN_0: // K3
//         case GPIO_PIN_8: // K1
//         case GPIO_PIN_13: // K2
//         {
//             event_t e = { .id = EVT_BTN_PRESS, .param = GPIO_Pin };
//             evt_push(&e);
//             break;
//         }
//     }
// }

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    event_t e = { .id=EVT_BTN_PRESS, .param=GPIO_Pin };
    evt_push(&e);
}
