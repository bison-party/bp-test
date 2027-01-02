#include "bp-test-common/exec.h"

void bp_test_executor_init(bp_test_executor_t *ex, const bp_test_executor_impl_t *impl, bool ts) {
    *(const bp_test_executor_impl_t **)&ex->impl = impl;
    *(bool *)&ex->timeout_support = ts;
}

static bool bp_test_local_exec(bp_test_executor_t *ex, bp_test_logger_t *lgr, 
        const bp_test_seq_t *seq, bp_test_pos_t *final_pos, bp_test_step_result_t *final_result);

static const bp_test_executor_impl_t BP_TEST_LOCAL_EXECUTOR_IMPL = {
    .exec = bp_test_local_exec
};

bp_test_executor_t BP_TEST_LOCAL_EXECUTOR = 
    bp_test_executor_init_static(&BP_TEST_LOCAL_EXECUTOR_IMPL, false);

const bp_test_executor_dptr_t BP_TEST_LOCAL_EXECUTOR_DPTR = {
    .ptr = &BP_TEST_LOCAL_EXECUTOR
};

static bool bp_test_local_exec(bp_test_executor_t *ex, bp_test_logger_t *lgr, 
        const bp_test_seq_t *seq, bp_test_pos_t *final_pos, bp_test_step_result_t *final_result) {
    (void)ex;

    bp_test_context_t ctx = {0};
    bp_test_context_init(&ctx, lgr, seq);

    bp_test_context_on_enter_seq(&ctx);

    const bp_test_pos_t *pos = bp_test_context_pos_get(&ctx);

    if (!pos) {
        // The `result` parameter will be ignored int his case as `pos` is `NULL`.
        // Still passing `BP_TEST_STEP_ACTION_CONTINUE` here slightly redundantly
        // just to remind us all that a sequence with no steps is an automatic pass!
        bp_test_context_on_exit_seq(&ctx, BP_TEST_STEP_RESULT_CONTINUE);

        if (final_pos) {
            *final_pos = (bp_test_pos_t) {
                .seq = seq,
                .step = NULL,
                .step_index = 0
            };
        }

        if (final_result) {
            *final_result = BP_TEST_STEP_RESULT_CONTINUE;
        }

        return true;
    }

    while (true) {
        bp_test_step_result_t result;

        bp_test_context_on_enter_step(&ctx); 

        switch (bp_test_context_setjmp(&ctx)) {
        case 0: 
            result = pos->step->routine(&ctx, pos->step->cookie);
            break;

        case BP_TEST_STEP_RESULT_CONTINUE:
            result = BP_TEST_STEP_RESULT_CONTINUE;
            break;

        case BP_TEST_STEP_RESULT_EARLY_PASS:
            result = BP_TEST_STEP_RESULT_EARLY_PASS;
            break;

        /* 
         * All failure codes just get converted to RESULT_FAIL.
         * This is alright, as a test step should really never be returning other failure
         * codes explicitly.
         */
        case BP_TEST_STEP_RESULT_FAIL:
        default:
            result = BP_TEST_STEP_RESULT_FAIL;
            break;
        }

        bp_test_context_on_exit_step(&ctx, result);

        if (result != BP_TEST_STEP_RESULT_CONTINUE ||
            !bp_test_pos_has_next(pos)) {
            bp_test_context_on_exit_seq(&ctx, result);

            if (final_pos) {
                *final_pos = *pos;
            }

            if (final_result) {
                *final_result = result;
            }

            return bp_test_step_result_is_pass(result);
        }

        bp_test_context_pos_next(&ctx);
    };
}
