#ifndef BP_TEST_COMMON_EXEC_H
#define BP_TEST_COMMON_EXEC_H

#include "bp-test-common/seq.h"
#include "bp-test-common/context.h"

typedef struct bp_test_executor_t bp_test_executor_t;
typedef struct bp_test_executor_impl_t bp_test_executor_impl_t;

/**
 * @brief A test executor is an object which is capable of running a test sequence!
 * 
 * The most primitive executor will likely just run each step sequentially in the current
 * environment. A more complex executor may for example fork a process for the test (on posix) or
 * run the test over the network somehow.
 *
 * The idea is that a test sequence may be executed in different ways depending on your setup!
 */
struct bp_test_executor_t {
    const bp_test_executor_impl_t * const impl;
};

struct bp_test_executor_impl_t {
    /**
     * @see `bp_test_exec_seq`
     */
    bool (*exec_seq)(bp_test_executor_t *ex, bp_test_logger_t *lgr, const bp_test_seq_t *seq, 
        bp_test_pos_t *final_pos, bp_test_step_action_t *final_result);
};

/**
 * @brief Initialize the executor base class.
 *
 * @param ex    The test executor to initialize. Always Non-NULL.
 * @param impl  implementation. Always Non-NULL.
 */
void bp_test_executor_init_base(bp_test_executor_t *ex, const bp_test_executor_impl_t *impl);

/**
 * @brief Execute a test sequence.
 *
 * Abstractly, a test sequence is executed by running each test step one after the other until
 * until a step returns EARLY_PASS, a step returns FAIL, or there are no more steps to 
 * execute.
 *
 * The test executor should always have the on_enter/exit_seq logger handlers called at the
 * beginning/end of the sequence execution. Additionally, the on_enter/exit_step handlers
 * should be called for every step which is executed.
 *
 * @param[in] ex            The test executor. Always Non-NULL.
 * @param[in] lgr           The logger to use.
 * @param[in] seq           The test sequence to execute. Always Non-NULL.
 * @param[out] final_pos    The position of the last step to execute. 
 * @param[out] final_result The result of the last step to execute.
 *
 * @return `true` if and only if the test sequence succeeded.
 *
 * In the case that `seq` is an empty test sequence, `final_pos` (when given) will be given value
 * `(seq, NULL)` for fields `(seq, step)`. `final_result` (when given) will be given value 
 * `BP_TEST_STEP_ACTION_CONTINUE`.
 */
static inline bool bp_test_exec_seq(bp_test_executor_t *ex, bp_test_logger_t *lgr, 
        const bp_test_seq_t *seq, bp_test_pos_t *final_pos, bp_test_step_action_t *final_result) {
    return ex->impl->exec_seq(ex, lgr, seq, final_pos, final_result);
}

/**
 * @brief This is the most basic and portable of test executors.
 *
 * It will run the test sequence entirely in the current thread.
 */
extern bp_test_executor_t * const BP_TEST_LOCAL_EXECUTOR;

#endif
