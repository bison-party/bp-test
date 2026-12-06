#include "test-common/exec.h"

bool bp_test_exec(bp_test_logger_t *lgr, const bp_test_seq_t *seq, bp_test_pos_t *final_pos, 
        bp_test_step_action_t *final_result) {

    bp_test_context_t ctx = {0};
    bp_test_context_init(&ctx, lgr, seq);

    bp_test_context_on_enter_seq(&ctx);

    const bp_test_pos_t *pos = bp_test_context_pos_get(&ctx);

    if (!pos) {
        // The `result` parameter will be ignored int his case as `pos` is `NULL`.
        // Still passing `BP_TEST_STEP_ACTION_CONTINUE` here slightly redundantly
        // just to remind us all that a sequence with no steps is an automatic pass!
        bp_test_context_on_exit_seq(&ctx, BP_TEST_STEP_ACTION_CONTINUE);

        if (final_pos) {
            *final_pos = (bp_test_pos_t) {
                .seq = seq,
                .step = NULL,
                .step_index = 0
            };
        }

        if (final_result) {
            *final_result = BP_TEST_STEP_ACTION_CONTINUE;
        }

        return true;
    }

    while (true) {
        bp_test_step_action_t result;

        bp_test_context_on_enter_step(&ctx); 

        switch (bp_test_context_setjmp(&ctx)) {
        case 0: 
            result = pos->step->routine(&ctx, pos->step->cookie);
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

        bp_test_context_on_exit_step(&ctx, result);

        if (!bp_test_pos_has_next(pos)) {
            bp_test_context_on_exit_seq(&ctx, result);

            if (final_pos) {
                *final_pos = *pos;
            }

            if (final_result) {
                *final_result = BP_TEST_STEP_ACTION_CONTINUE;
            }

            return bp_test_step_action_is_pass(result);
        }

        bp_test_context_pos_next(&ctx);
    };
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



