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


#ifndef BP_TEST_COMMON_CTX_MAP_CAP
/**
 * @brief Static capacity of test context map.
 */
#define BP_TEST_COMMON_CTX_MAP_CAP 32
#endif

typedef struct bp_test_context_impl_t bp_test_context_impl_t;

/**
 * @brief The context passed between test steps during test execution.
 */
struct bp_test_context_t {
    /**
     * @brief The logger which can be used to output messages during test step execution.
     *
     * OPTIONAL field.
     *
     * @warning
     *      The logger pointed to here is __NOT__ owned by this structure. It is not cleaned
     *      up in any way!
     */
    bp_test_logger_t * const lgr;

    /**
     * @brief The test sequence being executed.
     */
    const bp_test_seq_t *seq;

    /**
     * @brief The test step being executed.
     */
    const bp_test_step_t *step;

    /**
     * @brief The index of the test step in `seq`.
     */
    size_t step_index;

    /**
     * @brief test context key value map.
     *
     * The purpose of this structure is preserve state across test steps.
     * You may want to store a value in one step, and use it in a following step.
     *
     * @warning 
     *      Keys and values in the map most persist across steps! __NEVER__ store a reference
     *      to a local variable in `value` or `key`. 
     */
    struct {
        /**
         * @brief A pointer to a string literal.
         *
         * Non-NULL if and only if this pair is occupied.
         */
        const char *key;

        /**
         * @brief An arbitrary pointer. 
         *
         * Non-NULL if and only if this pair is occupied.
         */
        void *value;
    } map[BP_TEST_COMMON_CTX_MAP_CAP];

    /**
     * @brief jump buffer used for exiting test from arbitrary position.
     */
    jmp_buf jb;
};

/**
 * @brief Initialize a test context.
 *
 * @param ctx   The context to initialize. Always Non-NULL.
 * @param lgr   The logger to use during test step execution.
 *
 * @warning     This does not set, `seq`, `step`, `step_index`, or `jb`.
 */
void bp_test_context_init(bp_test_context_t *ctx, bp_test_logger_t *lgr);

/**
 * @brief Safely set the sequence of `ctx`.
 */
static inline void bp_test_context_set_seq(bp_test_context_t *ctx, bp_test_seq_t *seq) {
    ctx->seq = seq;
}

/**
 * @brief Safeley set the step of `ctx`.
 */
static inline void bp_test_context_set_step(bp_test_context_t *ctx, bp_test_step_t *step, size_t step_index) {
    ctx->step = step;
    ctx->step_index = step_index;
}

/**
 * @brief Store a key value pair inside the context's static map.
 *
 * @param ctx   The context. Always Non-NULL.
 * @param key   The string key. 
 * @param value The value.
 *
 * If either `key` or `value` are NULL, this function will explicitly ignore the put request.
 *
 * @warning `key` and `value` MUST have indefinite lifetimes! A reference to a local variable
 *          of a single step should NEVER be put into the context map.
 *
 * @return True if and only if `key` was put into the map.
 */
bool bp_test_context_put(bp_test_context_t *ctx, const char *key, void *value);

/**
 * @brief Remove a key from the context's static map.
 *
 * @param ctx   The context. Always Non-NULL.
 * @param key   The key to remove. 
 *
 * If `key` is `NULL`, `false` is returned immediately.
 *
 * @return `true` if and only if `key` is found in the map. If so, it is gauranteed to be
 * removed.
 */
bool bp_test_context_remove(bp_test_context_t *ctx, const char *key);

/**
 * @brief Get a value from the context's static map.
 *
 * @param ctx   The context. Always Non-NULL.
 * @param key   The key to lookup.
 *
 * @return The value associated with `key`. `NULL` if `key` is not in the map.
 */
void *bp_test_context_get(bp_test_context_t *ctx, const char *key);

/**
 * @brief Declare return point for a test step.
 *
 * @param ctx   The context.
 *
 * @warning     This is a macro around `setjmp` and thus can only be used in expressions/conditions.
 */
#define bp_test_context_setjmp(ctx) \
    setjmp((ctx)->jb)

/**
 * @brief Leave a test step early.
 *
 * This should only ever be called from within a test step!
 *
 * @param ctx       The test context.
 * @param action    The action to perform after leaving.
 */
void bp_test_context_leave(bp_test_context_t *ctx, bp_test_step_action_t action);

static inline void bp_test_context_continue(bp_test_context_t *ctx) {
    bp_test_context_leave(ctx, BP_TEST_STEP_ACTION_CONTINUE);
}

static inline void bp_test_context_early_pass(bp_test_context_t *ctx) {
    bp_test_context_leave(ctx, BP_TEST_STEP_ACTION_EARLY_PASS);
}

static inline void bp_test_context_fail(bp_test_context_t *ctx) {
    bp_test_context_leave(ctx, BP_TEST_STEP_ACTION_FAIL);
}

#ifndef BP_TEST_COMMON_LOGF_BUFFER_CAP
/**
 * @brief The static buffer size of test logging functions.
 */
#define BP_TEST_COMMON_LOGF_BUFFER_CAP 256
#endif

#if BP_TEST_COMMON_LOGF_BUFFER_CAP == 0
#error "BP Test requires non-zero buffer capacity"
#endif

/**
 * @brief Variadic wrapper around `ctx->lgr`.
 *
 * It is advised that you always use helper macros below for logging!
 *
 * This should ONLY ever be exercised from within a test step!
 *
 * @warning If `ll` is `BP_TEST_LOG_LEVEL_ERROR` this will exit the test early!
 */
void bp_test_context_logf(bp_test_context_t *ctx, bp_test_log_level_t ll, unsigned int line, const char *func, const char *fmt, ...);

/*
 * NOTE: Log calls for ALL log levels are ALWAYS compiled in.
 *
 * Depending on how the virtual log endpoint is implemented, messaged can be ignored dynamically
 * instead of at compile time.
 */

#define BP_TEST_ERROR(ctx, fmt, ...) \
    bp_test_context_logf(ctx, BP_TEST_LOG_LEVEL_ERROR, __LINE__, __func__, fmt, ##__VA_ARGS__)

#define BP_TEST_WARN(ctx, fmt, ...) \
    bp_test_context_logf(ctx, BP_TEST_LOG_LEVEL_WARN, __LINE__, __func__, fmt, ##__VA_ARGS__)

#define BP_TEST_INFO(ctx, fmt, ...) \
    bp_test_context_logf(ctx, BP_TEST_LOG_LEVEL_INFO, __LINE__, __func__, fmt, ##__VA_ARGS__)

#define BP_TEST_DEBUG(ctx, fmt, ...) \
    bp_test_context_logf(ctx, BP_TEST_LOG_LEVEL_DEBUG, __LINE__, __func__, fmt, ##__VA_ARGS__)

// IDK, I mean is this even really enough information?
// Maybe we should have some sort of test position tbh?
// Maybe that would make things make more sense?
// IDK, I am having trouble focusing at the moment...
// Test position could be cool?
// We could advance the position? Instead of setting it manually tbh..
// That might be better imo... Keep things the way they are for the most part?
bp_test_step_action_t 

/**
 * @brief execute a single test step.
 *
 * @param step  The test step to execute. Alway Non-NULL.
 * @param ctx   The test context to pass to the step. Always Non-NULL.
 *
 * @return The action the step exits with.
 */
bp_test_step_action_t bp_test_step_execute(const bp_test_step_t *step, bp_test_context_t *ctx);

// I guess some random type shi idk...

#endif
