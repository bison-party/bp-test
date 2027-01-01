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
 *
 * @return `true` if and only if this entire suite passes!
 *
 * Remember that `bp-test-common` uses the `test.h` header only testing tool. Each test in this
 * suite runs one after the other in the calling thread! (The executor being tested may do 
 * more complex logic under the hood, but that is not our concern).
 */
bool suite_executor(const char *suite_name, bp_test_executor_dptr_t (*get_executor)(void));

/**
 * @brief The test local executor type.
 */
bool suite_local_executor(void);

#endif
