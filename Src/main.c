#include "main.h"
#include "mx_init.h"  // 包含 SystemClock_Config 和 MX_GPIO_Init 声明
#include "fsm_framework.h"
#include "app_states.h"
#include "led.h"
#include <string.h>

fsm_t global_fsm;

int main(void){
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();

    /* 初始化模块 */
    MX_USART1_UART_Init();
    buttons_init();
    // memset(soft_timers,0,sizeof(soft_timers));
    soft_timer_init();
    fsm_init(&global_fsm,state_idle);

    /* 心跳 LED 定时器 */
    soft_timer_start(0xFE,500,500);

    while(1){
        /* 检查软定时器并分发 EVT_TIMEOUT */
        soft_timers_check_and_dispatch();

        /* 处理事件队列 */
        event_t e;
        while(evt_pop(&e)){
            /* 心跳 LED 事件特殊处理 */
            if(e.id==EVT_TIMEOUT && (uint8_t)e.param==0xFE){
                heartbeat_led_toggle();
                continue;
            }
            fsm_dispatch(&global_fsm,&e);
        }

        /* 低功耗等待中断 */
        __WFI();
    }
}


#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
