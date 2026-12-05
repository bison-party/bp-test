#include "test-common/exec.h"

bool bp_test_exec(bp_test_logger_t *lgr, const bp_test_seq_t *seq, bp_test_pos_t *final_pos, 
        bp_test_step_action_t *final_result) {

    bp_test_context_t ctx = {0};
    bp_test_context_init(&ctx, lgr, seq);

    bp_test_context_on_enter_seq(&ctx);

    const bp_test_pos_t *pos;

    while ((pos = bp_test_context_pos_get(&ctx))) {
        bp_test_context_on_enter_step(&ctx); 

        bp_test_step_action_t result;

        switch (bp_test_context_setjmp(&ctx)) {
        case 0: 
            result = pos->step->bp_test_step(&ctx, pos->step->cookie);
            break;

        case BP_TEST_STEP_ACTION_CONTINUE:
            result = BP_TEST_STEP_ACTION_CONTINUE;
            break;

        case BP_TEST_STEP_ACTION_EARLY_PASS:
            result = BP_TEST_STEP_ACTION_EARLY_PASS;
            break;

        case BP_TEST_STEP_ACTION_FAIL:
        default:
            result = BP_TEST_STEP_ACTION_FAIL;
            break;
        }
    }

    return false;
}


/*
bp_test_step_action_t bp_test_step_execute(const bp_test_step_t *step, bp_test_context_t *ctx) {
    if (ctx->impl->on_enter_step) {
        ctx->impl->on_enter_step(ctx, step);
    }

    bp_test_step_action_t result;

    switch (bp_test_context_setjmp(ctx)) {
    case 0: 
        result = step->bp_test_step(ctx, step->cookie);
        break;

    case BP_TEST_STEP_ACTION_CONTINUE:
        result = BP_TEST_STEP_ACTION_CONTINUE;
        break;

    case BP_TEST_STEP_ACTION_EARLY_PASS:
        result = BP_TEST_STEP_ACTION_EARLY_PASS;
        break;

    case BP_TEST_STEP_ACTION_FAIL:
    default:
        result = BP_TEST_STEP_ACTION_FAIL;
        break;
    }

    if (ctx->impl->on_exit_step) {
        ctx->impl->on_exit_step(ctx, step, result);    
    }

    return result;
}
*/



