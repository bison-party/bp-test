#ifndef BP_TEST_COMMON_EXEC_H
#define BP_TEST_COMMON_EXEC_H

#include "bp-test-common/seq.h"
#include "bp-test-common/context.h"

/**
 * @brief Execute a test sequence.
 *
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
bool bp_test_exec(bp_test_logger_t *lgr, const bp_test_seq_t *seq, bp_test_pos_t *final_pos, 
        bp_test_step_action_t *final_result);

#endif
