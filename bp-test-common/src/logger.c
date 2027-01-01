
#include "bp-test-common/logger.h"
#include "bp-test-common/misc.h"

void bp_test_logger_init(bp_test_logger_t *lgr, const bp_test_logger_impl_t *impl) {
    *(const bp_test_logger_impl_t **)&(lgr->impl) = impl; 
}

void bp_test_logger_deinit(bp_test_logger_t *lgr) {
    *(const bp_test_logger_impl_t **)&(lgr->impl) = NULL; 
}

static const bp_test_logger_impl_t BP_TEST_NOOP_LOGGER_IMPL = { 0 };
static bp_test_logger_t BP_TEST_NOOP_LOGGER_VAL = bp_test_logger_init_static(&BP_TEST_NOOP_LOGGER_IMPL);
bp_test_logger_t * const BP_TEST_NOOP_LOGGER = &BP_TEST_NOOP_LOGGER_VAL;
const bp_test_logger_dptr_t BP_TEST_NOOP_LOGGER_DPTR = {
    .ptr = BP_TEST_NOOP_LOGGER,
    .destroy = bp_test_logger_noop_destroy
};

static void bp_tcl_on_enter_seq(bp_test_logger_t *lgr, const bp_test_seq_t *seq);
static void bp_tcl_on_enter_step(bp_test_logger_t *lgr, const bp_test_pos_t *pos);
static void bp_tcl_log_from_test_step(bp_test_logger_t *lgr, const bp_test_pos_t *pos, 
        bp_test_log_level_t ll, unsigned int line, const char *func, const char *msg);
static void bp_tcl_on_exit_step(bp_test_logger_t *lgr, const bp_test_pos_t *pos,
        bp_test_step_action_t result);
static void bp_tcl_on_exit_seq(bp_test_logger_t *lgr, const bp_test_pos_t *pos,
        bp_test_step_action_t result);

static const bp_test_logger_impl_t BP_TEST_COUNTING_LOGGER_IMPL = {
    .on_enter_seq = bp_tcl_on_enter_seq,
    .on_enter_step = bp_tcl_on_enter_step,
    .log_from_test_step = bp_tcl_log_from_test_step,
    .on_exit_step = bp_tcl_on_exit_step,
    .on_exit_seq = bp_tcl_on_exit_seq,
};

void bp_test_counting_logger_init(bp_test_counting_logger_t *clgr, bp_test_logger_dptr_t wrapped_lgr) {
    bp_test_logger_init(&clgr->lgr, &BP_TEST_COUNTING_LOGGER_IMPL);
    
    clgr->num_seqs_entered = 0;
    clgr->num_steps_entered = 0;
    clgr->num_log_calls = 0;
    clgr->num_steps_exited = 0;
    clgr->num_seqs_exited = 0;

    clgr->wrapped_lgr = wrapped_lgr;
}

void bp_test_counting_logger_deinit(bp_test_counting_logger_t *clgr) {
    bp_test_logger_destroy(&(clgr->wrapped_lgr));
    bp_test_logger_deinit(&(clgr->lgr));
}

static void bp_tcl_on_enter_seq(bp_test_logger_t *lgr, const bp_test_seq_t *seq) {
    bp_test_counting_logger_t *clgr = bp_test_container_of(lgr, bp_test_counting_logger_t, lgr);

    clgr->num_seqs_entered++;
    bp_test_logger_on_enter_seq(clgr->wrapped_lgr.ptr, seq);
}

static void bp_tcl_on_enter_step(bp_test_logger_t *lgr, const bp_test_pos_t *pos) {
    bp_test_counting_logger_t *clgr = bp_test_container_of(lgr, bp_test_counting_logger_t, lgr);

    clgr->num_steps_entered++;
    bp_test_logger_on_enter_step(clgr->wrapped_lgr.ptr, pos);
}

static void bp_tcl_log_from_test_step(bp_test_logger_t *lgr, const bp_test_pos_t *pos, 
        bp_test_log_level_t ll, unsigned int line, const char *func, const char *msg) {
    bp_test_counting_logger_t *clgr = bp_test_container_of(lgr, bp_test_counting_logger_t, lgr);

    clgr->num_log_calls++;
    bp_test_logger_log_from_test_step(clgr->wrapped_lgr.ptr, pos, ll, line, func, msg);
}

static void bp_tcl_on_exit_step(bp_test_logger_t *lgr, const bp_test_pos_t *pos,
        bp_test_step_action_t result) {
    bp_test_counting_logger_t *clgr = bp_test_container_of(lgr, bp_test_counting_logger_t, lgr);

    clgr->num_steps_exited++;
    bp_test_logger_on_exit_step(clgr->wrapped_lgr.ptr, pos, result);
}

static void bp_tcl_on_exit_seq(bp_test_logger_t *lgr, const bp_test_pos_t *pos,
        bp_test_step_action_t result) {
    bp_test_counting_logger_t *clgr = bp_test_container_of(lgr, bp_test_counting_logger_t, lgr);

    clgr->num_seqs_exited++;
    bp_test_logger_on_exit_seq(clgr->wrapped_lgr.ptr, pos, result);
}
