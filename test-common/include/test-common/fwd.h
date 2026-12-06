#ifndef BP_TEST_COMMON_FWD_H
#define BP_TEST_COMMON_FWD_H

#include <stdint.h>
#include <stdbool.h>

/*
 * @file Some forward typedefs and constants.
 */

/**
 * @brief How a test sequence should behave after a step completes.
 *
 * This is an `int` to confirm to return code argument taken by `longjmp`.
 */
typedef int bp_test_step_action_t;

/**
 * @brief A test step succeeded. Test execution should continue to the next step.
 */
#define BP_TEST_STEP_ACTION_CONTINUE 1

/**
 * @brief A test step succeeded. The test does not need to continue with following steps.
 */
#define BP_TEST_STEP_ACTION_EARLY_PASS 2

/**
 * @brief A test step failed. The test should not continue with following steps.
 */
#define BP_TEST_STEP_ACTION_FAIL 3

/**
 * @brief Does an action code signify that a step/sequence passed?
 *
 * @param action    The action returned after executing a step or sequence.
 *
 * @return `true` if and only if `action` is a passing code.
 */
static inline bool bp_test_step_action_is_pass(bp_test_step_action_t action) {
    return action != BP_TEST_STEP_ACTION_FAIL;
}

typedef uint8_t bp_test_log_level_t;

#define BP_TEST_LOG_LEVEL_ERROR 0
#define BP_TEST_LOG_LEVEL_WARN 1
#define BP_TEST_LOG_LEVEL_INFO 2
#define BP_TEST_LOG_LEVEL_DEBUG 3

typedef struct bp_test_step_t bp_test_step_t;
typedef struct bp_test_seq_t bp_test_seq_t;
typedef struct bp_test_pos_t bp_test_pos_t;
typedef struct bp_test_context_t bp_test_context_t;
typedef struct bp_test_logger_t bp_test_logger_t;

#endif
