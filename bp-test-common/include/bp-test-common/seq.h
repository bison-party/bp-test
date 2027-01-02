#ifndef BP_TEST_COMMON_SEQ_H 
#define BP_TEST_COMMON_SEQ_H

#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdlib.h> // Just used for `size_t`.

#include "bp-test-common/fwd.h"
#include "bp-test-common/logger.h"
#include "bp-test-common/cookie.h"

/**
 * @brief A single test step.
 */
struct bp_test_step_t {
    /**
     * @brief Name of the test step. Always Non-NULL.
     */
    const char *name;

    /**
     * @brief An optional cookie to use for this step.
     */
    const void *cookie;

    /**
     * @brief An optional cookie implementation for `cookie`.
     *
     * If `cookie_impl` is provided, `cookie` __MUST__ be Non-NULL.
     */
    const bp_test_cookie_impl_t *cookie_impl;

    /**
     * @brief A timeout for the step in seconds. A timeout of 0 means no
     * timeout.
     * 
     * __NOTE__ A test executor need not support timeouts. This field may be entirely
     * ignored depending on what executes this step!
     */
    unsigned int timeout;

    /**
     * @brief The test step routine. Always Non-NULL.
     *
     * @param[in] ctx       The test context.
     * @param[in] cookie    The stateless cookie.
     *
     * The actual test step behavior must __ONLY__ either accept no cookie at all, or 
     * cookies of the same type!
     *
     * Formally, if `step_a->routine == step_b->routine` then
     * `step_a->cookie_impl == step_b->cookie_impl`.
     *
     * @return Action code describing what to do after this step completes.
     */
    bp_test_step_result_t (*routine)(bp_test_context_t *ctx, const void *cookie);
};

/**
 * @brief Compute the hash of a test step.
 *
 * @param test_step The test step to hash. Always Non-NULL.
 *
 * @return A hash value which is a function of the test step's handler and its cookie
 * (optionally).
 */
unsigned int bp_test_step_hash(const bp_test_step_t *test_step);

/**
 * @brief compare two test steps for equality.
 *
 * @param test_step0 A test step. Always Non-NULL.
 * @param test_step1 Another test step. Always Non-NULL.
 *
 * @return `true` iff both test steps are semantically equal.
 */
bool bp_test_step_equals(const bp_test_step_t *test_step0, const bp_test_step_t *test_step1);

/**
 * @brief A sequence of test steps.
 */
struct bp_test_seq_t {
    /**
     * @brief Name of the full test sequence. Always Non-NULL.
     */
    const char *name; 

    /**
     * @brief A NULL terminated table of pointers to the steps of this sequence. Always Non-NULL.
     *
     * @warning A test sequence __CAN__ be empty. In this case `steps` must point to a table
     *          containing just the NULL terminator.
     */
    const bp_test_step_t * const *steps;
};

/**
 * @brief   A pointer to a table which holds just a NULL pointer. This is included for convenience.
 *          Use this set of steps when you want to create a sequence with no steps. 
 */
static const bp_test_step_t * const BP_TEST_NO_STEPS[] = {
    NULL
};

/**
 * @brief Compute the hash of a test sequence.
 *
 * @param test_seq The test sequence to hash. Always Non-NULL.
 *
 * @return A combination of the hash value of all steps.
 */
unsigned int bp_test_seq_hash(const bp_test_seq_t *test_seq);

/**
 * @brief Compare two test sequences for equality.
 *
 * @param test_seq0 A test sequence. Always Non-NULL.
 * @param test_seq1 Another test sequence. Always Non-NULL.
 * 
 * @return Whether or not `test_seq0` is semantically equal to `test_seq1`.
 */
bool bp_test_seq_equals(const bp_test_seq_t *test_seq0, const bp_test_seq_t *test_seq1);

/**
 * @brief A position within a test sequence.
 */
struct bp_test_pos_t {
    /**
     * @brief A test sequence. Always Non-NULL.
     */
    const bp_test_seq_t *seq;

    /**
     * @brief A step within `seq`. 
     *
     * When NULL, this means the end of the sequence.
     */
    const bp_test_step_t *step;

    /**
     * @brief The index of `step` within `seq`.
     *
     * If `step` is NULL, this field has no meaning.
     */
    size_t step_index;
};

/**
 * @brief Advance a test position to the next test step.
 *
 * @param pos   Always Non-NULL.
 *
 * @return  `false` if `pos` already points to the final step. In which case `pos->step` is 
 *          advanced to NULL.  
 *          `false` if `pos->step` is already NULL.
 *          Otherwise, `pos-step` is advanced to the next step (which is gauranteed to be Non-NULL)
 *          `true` is returned.
 */
bool bp_test_pos_next(bp_test_pos_t *pos);

/**
 * @brief Is there a test step after the one pointed to by `pos`?
 *
 * @param pos   Always Non-NULL.
 *
 * @return  `false` if `pos` already points to the final step.
 *          `false` if `pos->step` is already NULL.
 *          Otherwise, `true`.
 */
bool bp_test_pos_has_next(const bp_test_pos_t *pos);

#endif
