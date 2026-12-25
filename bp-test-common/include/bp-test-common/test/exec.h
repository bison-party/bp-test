#ifndef BP_TEST_COMMON_TEST_EXEC_H
#define BP_TEST_COMMON_TEST_EXEC_H

#include <stdbool.h>
#include "bp-test-common/exec.h"

/**
 * @brief A test suite capable of testing any type of test executor.
 *
 * @param get_executor      Get a pointer to the executor to test.
 * @param return_executor   Return the executor pointer.
 *
 * @return `true` if and only if this entire suite passes!
 *
 * Note that `get_executor` may dynamically allocate an executor or just return a pointer
 * to a static executor. The choice is yours! At the beginning of each test in this suite, 
 * `get_executor` is called. Then at the end, `return_executor` is used to return the gotten pointer.
 *
 * Provide appropriate get/return endpoints depending on what type of executor you are testing!
 */
bool suite_test_executor(bp_test_executor_t *(*get_executor)(void),
        void (*return_executor)(bp_test_executor_t *));

#endif
