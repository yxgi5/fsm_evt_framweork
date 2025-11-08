#include "uart.h"
#include "main.h"
#include "event.h"

UART_HandleTypeDef huart1;
uint8_t uart_rx_byte;

/* 
 * UART 初始化
 * PA9 -> TX, PA10 -> RX
 * 中断接收模式，用于 EVT_UART_RX 事件
 */
void MX_USART1_UART_Init(void){
    __HAL_RCC_USART1_CLK_ENABLE();
    huart1.Instance = USART1;
    huart1.Init.BaudRate = 115200;
    huart1.Init.WordLength = UART_WORDLENGTH_8B;
    huart1.Init.StopBits = UART_STOPBITS_1;
    huart1.Init.Parity = UART_PARITY_NONE;
    huart1.Init.Mode = UART_MODE_TX_RX;
    huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart1.Init.OverSampling = UART_OVERSAMPLING_16;
    HAL_UART_Init(&huart1);

    /* 启动非阻塞接收 */
    HAL_UART_Receive_IT(&huart1, &uart_rx_byte, 1);
}

/*
 * UART 接收中断回调
 * 推送 EVT_UART_RX 事件
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){
    if(huart->Instance == USART1){
        event_t e = { .id = EVT_UART_RX, .param = uart_rx_byte };
        evt_push(&e);

        /* 重新启动接收 */
        HAL_UART_Receive_IT(&huart1, &uart_rx_byte, 1);
    }
}
