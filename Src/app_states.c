#include "app_states.h"
#include "led.h"
#include "soft_timer.h"
#include "fsm.h"
#include "uart.h"
#include "button.h"

extern fsm_t global_fsm;
extern UART_HandleTypeDef huart1;

/* FSM LED 用于状态显示 */
// #define FSM_LED_ID 1 // LED2 PF7
#define FSM_LED1_ID 1
#define FSM_LED2_ID 2
#define FSM_LED3_ID 3

typedef struct {
    uint8_t led_id;
    uint8_t timer_id;
    uint16_t key_pin;
} led_state_cfg_t;

static const led_state_cfg_t led_cfgs[] = {
    { FSM_LED1_ID, ST_LED1, K1_PIN },
    { FSM_LED2_ID, ST_LED2, K2_PIN },
    { FSM_LED3_ID, ST_LED3, K3_PIN },
};


bool state_idle(const event_t *e){
    /* 特殊事件处理 */
    if(e->id == Q_ENTRY_SIG){
        // fsm_led_off(FSM_LED_ID);
        fsm_led_off(FSM_LED1_ID);
        fsm_led_off(FSM_LED2_ID);
        fsm_led_off(FSM_LED3_ID);
        return true;
    }
    if(e->id == Q_EXIT_SIG){
        /* 退出 idle 状态时可以做一些处理，这里为空 */
        return true;
    }

    switch(e->id){
        // case Q_ENTRY_SIG: fsm_led_off(FSM_LED_ID); return true;
        case EVT_BTN_PRESS:
            /* 启动 blink 状态计时器 */
            // soft_timer_start(ST_BLINK_ID,5000,0);
            // fsm_led_on(FSM_LED_ID);
            // fsm_transition(&global_fsm,state_blink);
            if(e->param == K1_PIN){
                fsm_transition(&global_fsm, state_led1);
            } else if(e->param == K2_PIN){
                fsm_transition(&global_fsm, state_led2);
            } else if(e->param == K3_PIN){
                fsm_transition(&global_fsm, state_led3);
            }
            return true;

        case EVT_UART_RX:
            HAL_UART_Transmit(&huart1,(uint8_t*)&e->param,1,10);
            return true;

        default:
            return false;
    }
}

bool state_led_common(const event_t *e, int idx){
    const led_state_cfg_t *cfg = &led_cfgs[idx];

    if(e->id == Q_ENTRY_SIG){
        fsm_led_on(cfg->led_id);
        soft_timer_start(cfg->timer_id, 5000, 0);
        return true;
    }
    if(e->id == Q_EXIT_SIG){
        fsm_led_off(cfg->led_id);
        return true;
    }

    switch(e->id){
        case EVT_TIMEOUT:
            if((uint8_t)e->param == cfg->timer_id){
                fsm_transition(&global_fsm, state_idle);
                return true;
            }
            break;

        case EVT_BTN_PRESS:
            if(e->param == K1_PIN) fsm_transition(&global_fsm, state_led1);
            else if(e->param == K2_PIN) fsm_transition(&global_fsm, state_led2);
            else if(e->param == K3_PIN) fsm_transition(&global_fsm, state_led3);
            return true;

        case EVT_UART_RX:
            HAL_UART_Transmit(&huart1, (uint8_t*)&e->param, 1, 10);
            return true;

        default:
            break;
    }
    return false;
}


// bool state_led1(const event_t *e){
//     /* 特殊事件处理 */
//     if(e->id == Q_ENTRY_SIG){
//         fsm_led_on(FSM_LED1_ID);
//         return true;
//     }
//     if(e->id == Q_EXIT_SIG){
//         /* 退出 blink 状态时关闭 LED */
//         fsm_led_off(FSM_LED1_ID);
//         return true;
//     }

//     switch(e->id){
//         // case Q_ENTRY_SIG: fsm_led_on(FSM_LED_ID); return true;
//         case EVT_TIMEOUT:
//             if((uint8_t)e->param==ST_LED1){
//                 // fsm_led_off(FSM_LED_ID);
//                 fsm_transition(&global_fsm,state_idle);
//                 return true;
//             }
//             return false;

//         case EVT_BTN_PRESS:
//             if(e->param == K1_PIN){
//                 /* 重启闪烁计时 */
//                 soft_timer_start(ST_LED1,5000,0);
//             } else if(e->param == K2_PIN){
//                 fsm_transition(&global_fsm, state_led2);
//             } else if(e->param == K3_PIN){
//                 fsm_transition(&global_fsm, state_led3);
//             }
//             return true;

//         case EVT_UART_RX:
//             HAL_UART_Transmit(&huart1,(uint8_t*)&e->param,1,10);
//             return true;

//         default:
//             return false;
//     }
// }


// bool state_led2(const event_t *e){
//     /* 特殊事件处理 */
//     if(e->id == Q_ENTRY_SIG){
//         fsm_led_on(FSM_LED2_ID);
//         return true;
//     }
//     if(e->id == Q_EXIT_SIG){
//         /* 退出 blink 状态时关闭 LED */
//         fsm_led_off(FSM_LED2_ID);
//         return true;
//     }

//     switch(e->id){
//         // case Q_ENTRY_SIG: fsm_led_on(FSM_LED_ID); return true;
//         case EVT_TIMEOUT:
//             if((uint8_t)e->param==ST_LED2){
//                 // fsm_led_off(FSM_LED_ID);
//                 fsm_transition(&global_fsm,state_idle);
//                 return true;
//             }
//             return false;

//         case EVT_BTN_PRESS:
//             if(e->param == K1_PIN){
//                 fsm_transition(&global_fsm, state_led1);
//             } else if(e->param == K2_PIN){
//                 /* 重启闪烁计时 */
//                 soft_timer_start(ST_LED2,5000,0);
//             } else if(e->param == K3_PIN){
//                 fsm_transition(&global_fsm, state_led3);
//             }
//             return true;

//         case EVT_UART_RX:
//             HAL_UART_Transmit(&huart1,(uint8_t*)&e->param,1,10);
//             return true;

//         default:
//             return false;
//     }
// }

// bool state_led3(const event_t *e){
//     /* 特殊事件处理 */
//     if(e->id == Q_ENTRY_SIG){
//         fsm_led_on(FSM_LED3_ID);
//         return true;
//     }
//     if(e->id == Q_EXIT_SIG){
//         /* 退出 blink 状态时关闭 LED */
//         fsm_led_off(FSM_LED3_ID);
//         return true;
//     }

//     switch(e->id){
//         // case Q_ENTRY_SIG: fsm_led_on(FSM_LED_ID); return true;
//         case EVT_TIMEOUT:
//             if((uint8_t)e->param==ST_LED3){
//                 // fsm_led_off(FSM_LED_ID);
//                 fsm_transition(&global_fsm,state_idle);
//                 return true;
//             }
//             return false;

//         case EVT_BTN_PRESS:
//             if(e->param == K1_PIN){
//                 fsm_transition(&global_fsm, state_led1);
//             } else if(e->param == K2_PIN){
//                 fsm_transition(&global_fsm, state_led2);
//             } else if(e->param == K3_PIN){
//                 /* 重启闪烁计时 */
//                 soft_timer_start(ST_LED3,5000,0);
//             }
//             return true;

//         case EVT_UART_RX:
//             HAL_UART_Transmit(&huart1,(uint8_t*)&e->param,1,10);
//             return true;

//         default:
//             return false;
//     }
// }
bool state_led1(const event_t *e){ return state_led_common(e, 0); }
bool state_led2(const event_t *e){ return state_led_common(e, 1); }
bool state_led3(const event_t *e){ return state_led_common(e, 2); }

