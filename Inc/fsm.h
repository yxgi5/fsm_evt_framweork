#ifndef FSM_H
#define FSM_H

#include <stdint.h>
#include <stdbool.h>
#include "event.h"

typedef bool (*state_fn_t)(const event_t *e);

typedef struct {
    state_fn_t cur_state;
} fsm_t;

void fsm_init(fsm_t *f, state_fn_t initial);
void fsm_transition(fsm_t *f, state_fn_t next);
void fsm_dispatch(fsm_t *f, const event_t *e);

/* 特殊事件，用于状态进入/退出 */
#define Q_ENTRY_SIG ((event_id_t)(-1))
#define Q_EXIT_SIG  ((event_id_t)(-2))

#endif
