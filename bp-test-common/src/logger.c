
#include "bp-test-common/logger.h"
#include "bp-test-common/deps.h"

void bp_test_logger_init(bp_test_logger_t *lgr, const bp_obj_impl_t *obj_impl, 
        const bp_test_logger_impl_t *lgr_impl) {
    bp_obj_init(&lgr->base, obj_impl);
    *(const bp_test_logger_impl_t **)&lgr->impl = lgr_impl; 
}

void bp_test_logger_deinit_static(bp_test_logger_t *lgr) {
    bp_obj_deinit_static(&lgr->base);
}

static void bp_tcl_on_enter_seq(bp_test_logger_t *lgr, const bp_test_seq_t *seq);
static void bp_tcl_on_enter_step(bp_test_logger_t *lgr, const bp_test_pos_t *pos);
static void bp_tcl_log_from_test_step(bp_test_logger_t *lgr, const bp_test_pos_t *pos, 
        bp_test_log_level_t ll, unsigned int line, const char *func, const char *msg);
static void bp_tcl_on_exit_step(bp_test_logger_t *lgr, const bp_test_pos_t *pos,
        bp_test_step_action_t result);
static void bp_tcl_on_exit_seq(bp_test_logger_t *lgr, const bp_test_pos_t *pos,
        bp_test_step_action_t result);

static const bp_obj_impl_t BP_TEST_COUNTING_LOGGER_OBJ_IMPL = {
    .deinit = (void (*)(bp_obj_t *))bp_test_counting_logger_deinit_static
};

static const bp_test_logger_impl_t BP_TEST_COUNTING_LOGGER_IMPL = {
    .on_enter_seq = bp_tcl_on_enter_seq,
    .on_enter_step = bp_tcl_on_enter_step,
    .log_from_test_step = bp_tcl_log_from_test_step,
    .on_exit_step = bp_tcl_on_exit_step,
    .on_exit_seq = bp_tcl_on_exit_seq,
};

void bp_test_counting_logger_init(bp_test_counting_logger_t *clgr, bp_test_logger_t *lgr) {
    bp_test_logger_init(&clgr->base, &BP_TEST_COUNTING_LOGGER_OBJ_IMPL, &BP_TEST_COUNTING_LOGGER_IMPL);
    
    clgr->num_seqs_entered = 0;
    clgr->num_steps_entered = 0;
    clgr->num_log_calls = 0;
    clgr->num_steps_exited = 0;
    clgr->num_seqs_exited = 0;

    // Remeber, this is totally allowed to be NULL.
    clgr->lgr = lgr;
}

void bp_test_counting_logger_deinit_static(bp_test_counting_logger_t *clgr) {
    bp_test_logger_deinit_static(&clgr->base);
}

static void bp_tcl_on_enter_seq(bp_test_logger_t *lgr, const bp_test_seq_t *seq) {
    bp_test_counting_logger_t *clgr = (bp_test_counting_logger_t *)lgr;

    clgr->num_seqs_entered++;
    
    if (clgr->lgr) {
        bp_test_logger_on_enter_seq(clgr->lgr, seq);
    }
}

static void bp_tcl_on_enter_step(bp_test_logger_t *lgr, const bp_test_pos_t *pos) {
    bp_test_counting_logger_t *clgr = (bp_test_counting_logger_t *)lgr;

    clgr->num_steps_entered++;
    
    if (clgr->lgr) {
        bp_test_logger_on_enter_step(clgr->lgr, pos);
    }
}

static void bp_tcl_log_from_test_step(bp_test_logger_t *lgr, const bp_test_pos_t *pos, 
        bp_test_log_level_t ll, unsigned int line, const char *func, const char *msg) {
    bp_test_counting_logger_t *clgr = (bp_test_counting_logger_t *)lgr;

    clgr->num_log_calls++;

    if (clgr->lgr) {
        bp_test_logger_log_from_test_step(clgr->lgr, pos, ll, line, func, msg);
    }
}

static void bp_tcl_on_exit_step(bp_test_logger_t *lgr, const bp_test_pos_t *pos,
        bp_test_step_action_t result) {
    bp_test_counting_logger_t *clgr = (bp_test_counting_logger_t *)lgr;

    clgr->num_steps_exited++;

    if (clgr->lgr) {
        bp_test_logger_on_exit_step(clgr->lgr, pos, result);
    }
}

static void bp_tcl_on_exit_seq(bp_test_logger_t *lgr, const bp_test_pos_t *pos,
        bp_test_step_action_t result) {
    bp_test_counting_logger_t *clgr = (bp_test_counting_logger_t *)lgr;

    clgr->num_seqs_exited++;

    if (clgr->lgr) {
        bp_test_logger_on_exit_seq(clgr->lgr, pos, result);
    }
}
