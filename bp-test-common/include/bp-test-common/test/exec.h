#ifndef BP_TEST_COMMON_TEST_EXEC_H
#define BP_TEST_COMMON_TEST_EXEC_H

#include <stdbool.h>
#include "bp-test-common/exec.h"

/**
 * @brief A test suite capable of testing any type of test executor.
 *
 * @param suite_name        The name of the suite. Always Non-NULL.
 * @param get_executor      Get a pointer to the executor to test. Always Non-NULL.
 *                          This is allowed return NULL in case of error. The result is always
 *                          NULL checked in this suite's tests!
 * @param return_executor   Return the executor pointer. Always Non-NULL.
 *
 * @return `true` if and only if this entire suite passes!
 *
 * Note that `get_executor` may dynamically allocate an executor or just return a pointer
 * to a static executor. The choice is yours! At the beginning of each test in this suite, 
 * `get_executor` is called. Then at the end, `return_executor` is used to return the gotten pointer.
 *
 * Provide appropriate get/return endpoints depending on what type of executor you are testing!
 *
 * Remember that `bp-test-common` uses the `test.h` header only testing tool. Each test in this
 * suite runs one after the other in the calling thread! (The executor being tested may do 
 * more complex logic under the hood, but that is not our concern).
 */
bool suite_executor(const char *suite_name, 
        bp_test_executor_t *(*get_executor)(void),
        void (*return_executor)(bp_test_executor_t *));

/**
 * @brief The test local executor type.
 */
bool suite_local_executor(void);

#endif
