#ifndef BP_TEST_COMMON_TEST_EXEC_H
#define BP_TEST_COMMON_TEST_EXEC_H

#include <stdbool.h>

#include "bp-test-common/exec.h"

/**
 * @brief Run a suite of test sequence execution tests!
 *
 * This feels confusing as we are testing a testing framework. Each test in this suite will 
 * likely use an executor to execute a predetermined test sequence with known expected results!
 *
 * @param suite_name        What this suite run should be called! This is needed because this
 *                          function can be used to test different types of executors! 
 *                          Always Non-NULL
 * @param get_executor      Get a fresh test executor! This need not allocate memory or do anything
 *                          fancy. If you are testing a stateless singleton for example, this would
 *                          just always return the smae pointer! Always Non-NULL
 * @param return_executor   Give back the executor returned from `get_executor`. In the case of
 *                          a dynamically allocated executor, this may actually free memory/call
 *                          destructors. For a static singleton, this need not be provided at all!
 *
 * @return `true` if and only if the suite succeeds.
 */
bool suite_exec(const char *suite_name,
        bp_test_executor_t *(*get_executor)(void), 
        void (*return_executor)(bp_test_executor_t *ex));

#endif
