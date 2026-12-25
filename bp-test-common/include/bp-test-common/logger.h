#ifndef BP_TEST_COMMON_LOGGER_H
#define BP_TEST_COMMON_LOGGER_H

#include <stddef.h>
#include <stdint.h>
#include "bp-core/obj.h"
#include "bp-test-common/fwd.h"

typedef struct bp_test_logger_impl_t bp_test_logger_impl_t;

/**
 * @brief A `bp_test_logger_t` is an interface for passing test output from the test executor
 * to some ingester.
 */
struct bp_test_logger_t {
    bp_obj_t base;
    const bp_test_logger_impl_t * const impl;
};

struct bp_test_logger_impl_t {
    /**
     * OPTIONAL
     *
     * @see `bp_test_logger_on_enter_seq`.
     */
    void (*on_enter_seq)(bp_test_logger_t *lgr, const bp_test_seq_t *seq);

    /**
     * OPTIONAL
     *
     * @see `bp_test_logger_on_enter_step`.
     */
    void (*on_enter_step)(bp_test_logger_t *lgr, const bp_test_pos_t *pos);

    /**
     * OPTIONAL
     *
     * @see `bp_test_logger_log_from_test_step`.
     */
    void (*log_from_test_step)(bp_test_logger_t *lgr, const bp_test_pos_t *pos, 
            bp_test_log_level_t ll, unsigned int line, const char *func, const char *msg);

    /**
     * OPTIONAL
     *
     * @see `bp_test_logger_on_exit_step`.
     */
    void (*on_exit_step)(bp_test_logger_t *lgr, const bp_test_pos_t *pos,
            bp_test_step_action_t result);

    /**
     * OPTIONAL
     *
     * @see `bp_test_logger_on_exit_seq`.
     */
    void (*on_exit_seq)(bp_test_logger_t *lgr, const bp_test_pos_t *pos,
            bp_test_step_action_t result);
};

/*
 * @warning Logger endpoints take positions into test sequences. This is to help give context
 * into the state of the executing test. __NOTE__ a test sequence, step, and position
 * may all be entirely temporary! __NEVER__ store the sequence pointer for later use! After
 * the test sequence completes, its very possible all of its resources are destroyed.
 *
 * If you need to store the name of a test for example, do a deep copy of the string. __NEVER__
 * shallow copy!
 */

/**
 * @brief Initialize the bp test logger base class.
 *
 * @param lgr           The logger to initialize. Always Non-NULL.
 * @param obj_impl       The base object implementation. Always Non-NULL.
 * @param lgr_impl      The logger implementation. Always Non-NULL.
 */
void bp_test_logger_init(bp_test_logger_t *lgr, const bp_obj_impl_t *obj_impl, 
        const bp_test_logger_impl_t *lgr_impl);

/**
 * @brief Deinitialize the logger base class fields.
 *
 * @param lgr   The logger base instance to deinitialize.
 */
void bp_test_logger_deinit_static(bp_test_logger_t *lgr);

/**
 * @brief Callback which is executed right before a test sequence is entered.
 *
 * @param lgr   The test logger. Alway Non-NULL.
 * @param seq   The sequence about to be entered. Always Non-NULL.
 */
static inline void bp_test_logger_on_enter_seq(bp_test_logger_t *lgr, const bp_test_seq_t *seq) {
    if (lgr->impl->on_enter_seq) {
        lgr->impl->on_enter_seq(lgr, seq);
    }
}

/**
 * @brief Callback which is executed right before a test step is entered.
 *
 * @param lgr           The test logger. Alway Non-NULL.
 * @param pos           The test position of the step which about to be entered. Always Non-NULL.
 */
static inline void bp_test_logger_on_enter_step(bp_test_logger_t *lgr, const bp_test_pos_t *pos) {
    if (lgr->impl->on_enter_step) {
        lgr->impl->on_enter_step(lgr, pos); 
    }
}

/**
 * @brief Logging endpoint which is useable from within an executing test step.
 *
 * @param lgr           This logger. Always Non-NULL.
 * @param pos           The test position of the step currently being executed. Always Non-NULL.
 * @param ll            The log level.
 * @param line          The line number of the log call.
 * @param func          The name of the function containing the line call. Always Non-NULL.
 * @param msg           The message to log. Always Non-NULL.
 */
static inline void bp_test_logger_log_from_test_step(bp_test_logger_t *lgr, const bp_test_pos_t *pos,
        bp_test_log_level_t ll, unsigned int line, const char *func, const char *msg) {
    if (lgr->impl->log_from_test_step) {
        lgr->impl->log_from_test_step(lgr, pos, ll, line, func, msg);
    }
}

/**
 * @brief Callback which is executed right after a step is exited.
 *
 * @param lgr           The test logger. Alway Non-NULL.
 * @param pos           The test position of the step which just executed. Always Non-NULL.
 * @param result        The resulting action of the test step.
 */
static inline void bp_test_logger_on_exit_step(bp_test_logger_t *lgr, const bp_test_pos_t *pos,
        bp_test_step_action_t result) {
    if (lgr->impl->on_exit_step) {
        lgr->impl->on_exit_step(lgr, pos, result);
    }
}

/**
 * @brief Callback which is executed right after a test sequence is exited.
 *
 * @param lgr           The test logger. Alway Non-NULL.
 * @param pos           The test position of the last step which executed.
 * @param result        The result of the last step which exited during the test sequence.
 *
 * @warning Note that `pos` is __OPTIONAL__ here. This is to cover the case where a sequence with
 *          no steps is executed. In this case, `pos` must be `NULL` and `result` must
 *          be `BP_TEST_STEP_ACTION_CONTINUE`.
 */
static inline void bp_test_logger_on_exit_seq(bp_test_logger_t *lgr, const bp_test_pos_t *pos,
        bp_test_step_action_t result) {
    if (lgr->impl->on_exit_seq) {
        lgr->impl->on_exit_seq(lgr, pos, result);
    }
}

typedef struct bp_test_counting_logger_t bp_test_counting_logger_t;

/**
 * @brief A simple composite logger whose primary purpose is for testing test executor behavrior.
 */
struct bp_test_counting_logger_t {
    bp_test_logger_t base;

    /*
     * Counting fields below are intended to be accessed directly.
     */

    size_t num_seqs_entered;
    size_t num_steps_entered;
    size_t num_log_calls;
    size_t num_steps_exited;
    size_t num_seqs_exited;

    /**
     * OPTIONAL 
     *
     * @brief all logging behavior will be forwarded to this logger unmodified.
     *
     * __Unowned Pointer__
     */
    bp_test_logger_t *lgr;
};

/**
 * @brief Initialize a counting logger.
 *
 * @param clgr  The counting logger to initialize. Always Non-NULL.
 * @param lgr   The logger to be wrapped.
 */
void bp_test_counting_logger_init(bp_test_counting_logger_t *clgr, bp_test_logger_t *lgr);

/**
 * @brief Deinitialize a counting logger.
 *
 * @param clgr The counting logger to deinit.
 */
void bp_test_counting_logger_deinit_static(bp_test_counting_logger_t *clgr);

#endif
