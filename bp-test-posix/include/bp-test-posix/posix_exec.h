#ifndef BP_TEST_POSIX_EXEC_H
#define BP_TEST_POSIX_EXEC_H

#include "bp-test-common/exec.h"

/**
 * @brief Singleton executor which executes each test sequence in a child process.
 */
extern bp_test_executor_t BP_TEST_POSIX_EXECUTOR;

/**
 * @brief The dptr version of `BP_TEST_POSIX_EXECUTOR`.
 *
 * The destructor does nothing!
 */
extern const bp_test_executor_dptr_t BP_TEST_POSIX_EXECUTOR_DPTR;

#endif
