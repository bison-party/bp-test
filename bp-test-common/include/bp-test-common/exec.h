#ifndef BP_TEST_COMMON_EXEC_H
#define BP_TEST_COMMON_EXEC_H

#include "bp-test-common/seq.h"
#include "bp-test-common/context.h"
#include "bp-test-common/misc.h"

typedef struct bp_test_executor_t bp_test_executor_t;
typedef struct bp_test_executor_impl_t bp_test_executor_impl_t;

/**
 * @brief A test executor is an object which is capable of executing a test sequence.
 *
 * The executor chosen shouldn't really have an affect on whether or not the test succeeds.
 * The executor more so determines *where* the test sequence runs.
 *
 * For example, a simple executor may just execute the steps in the calling thread. This
 * is sufficient but inconvenient. A failing test may crash the whole program. A more complex
 * executor (on linux) may fork a process for the sequence to execute in.
 */
struct bp_test_executor_t {
    const bp_test_executor_impl_t * const impl;

    /**
     * @brief Does this executor support test step timeouts?
     */
    const bool timeout_support;
};

bp_test_typedef_dptr(bp_test_executor)

struct bp_test_executor_impl_t {
    /**
     * @see bp_test_exec
     */
    bool (*exec)(bp_test_executor_t *ex, bp_test_logger_t *lgr, const bp_test_seq_t *seq, 
        bp_test_pos_t *final_pos, bp_test_step_result_t *final_result);
};

/**
 * @brief Initialize a test executor.
 *
 * Note that the base `bp_test_executor_t` type has no deinitializer.
 *
 * @param ex    The executor to init. Always Non-NULL.
 * @param impl  The vtable to use. Always Non-NULL.
 * @param ts    Timeout support. 
 */
void bp_test_executor_init(bp_test_executor_t *ex, const bp_test_executor_impl_t *impl, bool ts);

/**
 * @brief Test executor static initializer.
 *
 * Note that the base `bp_test_executor_t` type has no deinitializer.
 *
 * @param i     The executor implementation.
 * @param ts    
 */
#define bp_test_executor_init_static(i, ts) \
    (bp_test_executor_t) { .impl = i, .timeout_support = ts }


/**
 * @brief Execute a test sequence.
 *
 * @param[in] ex            The test executor being used.
 * @param[in] lgr           The logger to use.
 * @param[in] seq           The test sequence to execute. Always Non-NULL.
 * @param[out] final_pos    The position of the last step to execute. 
 * @param[out] final_result The result of the last step to execute.
 *
 * @return `true` if and only if the test sequence succeeded.
 *
 * In the case that `seq` is an empty test sequence, `final_pos` (when given) will be given value
 * `(seq, NULL)` for fields `(seq, step)`. `final_result` (when given) will be given value 
 * `BP_TEST_STEP_RESULT_CONTINUE`.
 *
 * A test sequence should have its steps executed in order, with appropriate logging handlers
 * being called between steps.
 */
static inline bool bp_test_exec(bp_test_executor_t *ex, bp_test_logger_t *lgr, 
        const bp_test_seq_t *seq, bp_test_pos_t *final_pos, bp_test_step_result_t *final_result) {
    return ex->impl->exec(ex, lgr, seq, final_pos, final_result);
}

/**
 * @brief A singleton test executor which runs all test steps in the current thread.
 */
extern bp_test_executor_t BP_TEST_LOCAL_EXECUTOR;

/**
 * @brief The dptr version of `BP_TEST_LOCAL_EXECUTOR`.
 *
 * The destructor does nothing!
 */
extern const bp_test_executor_dptr_t BP_TEST_LOCAL_EXECUTOR_DPTR;

#endif
