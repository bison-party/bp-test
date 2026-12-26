#ifndef BP_TEST_COMMON_CONTEXT_H 
#define BP_TEST_COMMON_CONTEXT_H

#include "bp-test-common/fwd.h"
#include "bp-test-common/seq.h"
#include <stddef.h>
#include <setjmp.h>
#include <stdbool.h>
#include <limits.h>

#ifndef BP_TEST_COMMON_CTX_MAP_CAP
/**
 * @brief Static capacity of test context map.
 */
#define BP_TEST_COMMON_CTX_MAP_CAP 32
#endif

#if BP_TEST_COMMON_CTX_MAP_CAP == 0
#error "BP Test Common Context Map must have non-zero size!"
#endif

/*
 * This is an extremely overkill check.
 *
 * Signed modulo arithmetic can only occur when indeces into the map can fit
 * into the `ssize_t` type. 
 *
 * I say this is overkill, because if the map capcity is even remotely this large,
 * there will likely be much more serious problems!
 */
#if BP_TEST_COMMON_CTX_MAP_CAP > SSIZE_MAX
#error "BP Test Common Context Map too large!"
#endif

typedef struct bp_test_context_impl_t bp_test_context_impl_t;

/**
 * @brief The context passed between test steps during test execution.
 *
 * @warning A test context exposes many different endpoints. __HOWEVER__ only a subset
 *          should ever be used during the execution of a test step.
 *          Functions below with the __TEST STEP SAFE__ label can be called within a step's
 *          routine. Other functions should __NEVER__ be called within a step's routine.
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
     * @brief The position of the executing test sequence.
     */
    bp_test_pos_t pos;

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

        /**
         * @brief Equivelant to `hash(key) % BP_TEST_COMMONG_CTX_MAP_CAP`.
         *
         * This value is important for removal. 
         *
         * Signed sizes are important for cyclic buffer modulus arithmetic!
         *
         * This value is undefined when this slot is unoccupied.
         */
        ssize_t ideal_pos;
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
 * @param seq   The test sequence this context is being used for. Always Non-NULL.
 *
 * @warning     This leaves the jump buffer in an undefined state!
 */
void bp_test_context_init(bp_test_context_t *ctx, bp_test_logger_t *lgr, const bp_test_seq_t *seq);

/**
 * @brief Get a pointer to the test context's current position. __TEST STEP SAFE__
 *
 * @param ctx The context.
 *
 * @return  A pointer to the current position. `NULL` if `ctx`'s position points to its
 *          sequence's NULL terminator.
 */
static inline const bp_test_pos_t *bp_test_context_pos_get(bp_test_context_t *ctx) {
    if (ctx->pos.step) {
        return &(ctx->pos);
    }

    return NULL;
}

/**
 * @brief Advance a context's test sequence position.
 *
 * @param ctx   The context. Always Non-NULL.
 *
 * @return  A pointer to the current test position AFTER advancing. `NULL` is returned if
 *          there is no next step.
 */
static inline const bp_test_pos_t *bp_test_context_pos_next(bp_test_context_t *ctx) {
    if (bp_test_pos_next(&(ctx->pos))) {
        return &(ctx->pos);
    }

    return NULL;
}

/**
 * @brief Store a key value pair inside the context's static map. __TEST STEP SAFE__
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
 * @return True if and only if `key` was put into the map. Note that this includes if 
 *         `key`'s string value already appears as a key in the map, in which case,
 *         the existing key and value are swapped out for `key` and `value`.
 */
bool bp_test_context_put(bp_test_context_t *ctx, const char *key, void *value);

/**
 * @brief Remove a key from the context's static map. __TEST STEP SAFE__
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
 * @brief Get a value from the context's static map. __TEST STEP SAFE__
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
 * @brief Context wrapper around `bp_test_logger_on_enter_seq`.
 */
static inline void bp_test_context_on_enter_seq(bp_test_context_t *ctx) {
    if (ctx->lgr) {
        bp_test_logger_on_enter_seq(ctx->lgr, ctx->pos.seq);
    }
}

/**
 * @brief Context wrapper around `bp_test_logger_on_enter_step`.
 */
static inline void bp_test_context_on_enter_step(bp_test_context_t *ctx) {
    if (ctx->lgr) {
        bp_test_logger_on_enter_step(ctx->lgr, &(ctx->pos));
    }
}

/**
 * @brief Leave a test step early. __TEST STEP SAFE__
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
 * @brief Variadic wrapper around `ctx->lgr`. __TEST STEP SAFE__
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

#define BP_TEST_EXPECT_EQ(ctx, fmt, typ, exp, act) \
    do { \
        if ((typ)(exp) != (typ)(act)) { \
            BP_TEST_ERROR(ctx, "Comparison failure. expected=" fmt " actual=" fmt, (typ)(exp), (typ)(act)); \
        } \
    } while (0)

#define BP_TEST_EXPECT_EQ_INT(ctx, exp, act)     BP_TEST_EXPECT_EQ(ctx, "%d", int, exp, act)
#define BP_TEST_EXPECT_EQ_UINT(ctx, exp, act)    BP_TEST_EXPECT_EQ(ctx, "%u", unsigned int, exp, act)
#define BP_TEST_EXPECT_EQ_SIZE(ctx, exp, act)    BP_TEST_EXPECT_EQ(ctx, "%zu", size_t, exp, act)
#define BP_TEST_EXPECT_EQ_PTR(ctx, exp, act)     BP_TEST_EXPECT_EQ(ctx, "%p", const void *, exp, act)

#define BP_TEST_ASSERT_NON_NULL(ctx, ptr) \
    do { \
        if ((ptr) == NULL) { \
            BP_TEST_ERROR(ctx, "Pointer is NULL"); \
        } \
    } while (0)

#define BP_TEST_ASSERT_IS_NULL(ctx, ptr) \
    do { \
        if ((ptr) != NULL) { \
            BP_TEST_ERROR(ctx, "Pointer is not NULL unexpectedly"); \
        } \
    } while (0)

#define BP_TEST_ASSERT(ctx, cond) \
    do { \
        if (!(cond)) { \
            BP_TEST_ERROR(ctx, "Condition failed"); \
        } \
    } while (0)

#define BP_TEST_ASSERT_FALSE(ctx, cond) \
    do { \
        if (cond) { \
            BP_TEST_ERROR(ctx, "Condition succeeded unexpectedly"); \
        } \
    } while (0)

/**
 * @brief Context wrapper around `bp_test_logger_on_exit_step`.
 */
static inline void bp_test_context_on_exit_step(bp_test_context_t *ctx, bp_test_step_action_t result) {
    if (ctx->lgr) {
        bp_test_logger_on_exit_step(ctx->lgr, &(ctx->pos), result);
    }
}

/**
 * @brief Context wrapper around `bp_test_logger_on_exit_seq`.
 *
 * __NOTE__ If `ctx->pos` points to the NULL terminator, this function passes `(NULL, CONTINUE)`
 * to the logger for paramaters `(pos, result)`. As noted in `seq.h` and `logger.h`, this
 * is done to account for sequences which have no steps.
 */
static inline void bp_test_context_on_exit_seq(bp_test_context_t *ctx, bp_test_step_action_t result) {
    if (ctx->lgr) {
        const bp_test_pos_t *pos = bp_test_context_pos_get(ctx);

        // Remeber that for `on_exit_seq`, the passed position should be `NULL` if no steps ran.
        bp_test_logger_on_exit_seq(ctx->lgr, pos, pos ? result : BP_TEST_STEP_ACTION_CONTINUE);
    }
}

#endif
