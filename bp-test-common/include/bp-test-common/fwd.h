#ifndef BP_TEST_COMMON_FWD_H
#define BP_TEST_COMMON_FWD_H

#include <stdint.h>
#include <stdbool.h>

/*
 * @file Some forward typedefs and constants.
 */

/**
 * @brief The result of a single test step within a test sequence.
 *
 * Results with `FAIL` in their name expectedly represent a failure. When a test step
 * fails, the full test sequence should exit.
 *
 * These are non-zero `int`'s to confirm to return code argument taken by `longjmp`.
 */
typedef int bp_test_step_result_t;

/**
 * @brief A test step succeeded. Test execution should continue to the next step.
 */
#define BP_TEST_STEP_RESULT_CONTINUE 1

/**
 * @brief A test step succeeded. The test does not need to continue with following steps.
 */
#define BP_TEST_STEP_RESULT_EARLY_PASS 2

/**
 * @brief A test step failed "normally".
 */
#define BP_TEST_STEP_RESULT_FAIL 3

/**
 * @brief A test step took too long to complete.
 *
 * This is not intended to be explicitly returned by the test step routine.
 * The test executor should handle this case. (when the executor supports timeouts that is)
 */
#define BP_TEST_STEP_RESULT_FAIL_TIMEOUT 4

/**
 * @brief A test step could not be completed due to a failure with testing infrastructure.
 * 
 * This is not intended to be explicitly returned by the test step routine.
 * The test executor should handle this case.
 */
#define BP_TEST_STEP_RESULT_FAIL_INFRA 5

/**
 * @brief Does a test step result code signify that a step/sequence passed?
 *
 * @param result    The result returned after executing a step or sequence.
 *
 * @return `true` if and only if `result` is a passing code.
 */
static inline bool bp_test_step_result_is_pass(bp_test_step_result_t result) {
    return result == BP_TEST_STEP_RESULT_CONTINUE || result == BP_TEST_STEP_RESULT_EARLY_PASS;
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
