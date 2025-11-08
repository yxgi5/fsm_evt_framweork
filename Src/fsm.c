#include "fsm.h"

void fsm_init(fsm_t *f, state_fn_t initial){
    f->cur_state = initial;
    if(f->cur_state){
        event_t e = { .id = Q_ENTRY_SIG, .param = 0 };
        f->cur_state(&e);
    }
}

void fsm_transition(fsm_t *f, state_fn_t next){
    if(f->cur_state){
        event_t e = { .id = Q_EXIT_SIG, .param = 0 };
        f->cur_state(&e);
    }
    f->cur_state = next;
    if(f->cur_state){
        event_t e = { .id = Q_ENTRY_SIG, .param = 0 };
        f->cur_state(&e);
    }
}

void fsm_dispatch(fsm_t *f, const event_t *e){
    if(f->cur_state){
        bool handled=f->cur_state(e);
        (void)handled;
    }
}
