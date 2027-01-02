#include "bp-test-posix/posix_exec.h"

static bool bp_test_posix_exec(bp_test_executor_t *ex, bp_test_logger_t *lgr, const bp_test_seq_t *seq, 
    bp_test_pos_t *final_pos, bp_test_step_action_t *final_result);

static const bp_test_executor_impl_t BP_TEST_POSIX_EXECUTOR_IMPL = {
    .exec = bp_test_posix_exec
};

bp_test_executor_t BP_TEST_POSIX_EXECUTOR = {
    .impl = &BP_TEST_POSIX_EXECUTOR_IMPL
};

const bp_test_executor_dptr_t BP_TEST_POSIX_EXECUTOR_DPTR = 
    { .ptr = &BP_TEST_POSIX_EXECUTOR };

static bool bp_test_posix_exec(bp_test_executor_t *ex, bp_test_logger_t *lgr, const bp_test_seq_t *seq, 
    bp_test_pos_t *final_pos, bp_test_step_action_t *final_result) {

    // Fork a process.
    // with a pipe.
    
    return true;
}

