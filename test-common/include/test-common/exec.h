#ifndef BP_TEST_COMMON_EXEC_H
#define BP_TEST_COMMON_EXEC_H

#include "test-common/seq.h"
#include "test-common/context.h"

/**
 * @brief My back kinda hurts, imma take a break.
 */
bool bp_test_exec(const bp_test_seq_t *seq, bp_test_pos_t *final_pos, 
        bp_test_step_action_t *final_result);

#endif
