#ifndef BP_TEST_COMMON_SEQ_H 
#define BP_TEST_COMMON_SEQ_H

#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdlib.h> // Just used for `size_t`.

#include "test-common/deps.h"
#include "test-common/fwd.h"
#include "test-common/logger.h"
#include "test-common/cookie.h"

/**
 * @brief A single test step.
 */
struct bp_test_step_t {
    /**
     * @brief Name of the test step.
     */
    const char *name;

    /**
     * @brief An optional cookie to use for this step.
     */
    const void *cookie;

    /**
     * @brief An optional cookie implementation for `cookie`.
     *
     * If `cookie` is provided, but `cookie_impl` is not, this is OK! In this case, whichever
     * endpoints are not provided will be substituted with those found in 
     * `BP_TEST_COMMON_COOKIE_DEFAULT_IMPL`.
     *
     * If `cookie_impl` is provided, `cookie` __MUST__ be Non-NULL.
     */
    const bp_test_cookie_impl_t *cookie_impl;

    /**
     * @brief The test step.
     *
     * @param[in] ctx       The test context.
     * @param[in] cookie    The stateless cookie.
     *
     * The actual test step behavior must __ONLY__ either accept no cookie at all, or 
     * cookies of the same type!
     *
     * Formally, if `step_a->bp_test_step == step_b->bp_test_step` then
     * `step_a->cookie_impl == step_b->cookie_impl`.
     *
     * @return Action code describing what to do after this step completes.
     */
    bp_test_step_action_t (*bp_test_step)(bp_test_context_t *ctx, const void *cookie);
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
     * @brief Name of the full test sequence.
     */
    const char *name; 

    /**
     * @brief A NULL terminated table of pointers to the steps of this sequence.
     */
    const bp_test_step_t * const *steps;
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

#endif
