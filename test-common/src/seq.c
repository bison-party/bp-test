#include "test-common/seq.h"

unsigned int bp_test_step_hash(const bp_test_step_t *test_step) {
    uintptr_t hv = (uintptr_t)(test_step->bp_test_step);

    hv = ((hv >> 16) ^ hv) * 987821;
    hv = ((hv >> 16) ^ hv) * 987869;
    hv = ((hv >> 16) ^ hv);

    unsigned int fhv = (unsigned int)hv;

    if (test_step->cookie) {
        unsigned int cookie_hash;

        if (test_step->cookie_impl->hash) {
            cookie_hash = test_step->cookie_impl->hash(test_step->cookie);
        } else {
            cookie_hash = BP_TEST_COMMON_COOKIE_DEFAULT_IMPL.hash(test_step->cookie);
        }

        fhv = (31 * fhv) + cookie_hash;
    }

    return fhv;
}

bool bp_test_step_equals(const bp_test_step_t *test_step0, const bp_test_step_t *test_step1) {
    if (test_step0 == test_step1) {
        return true;
    }

    if (test_step0->bp_test_step != test_step1->bp_test_step) {
        return false; 
    }

    if (test_step0->cookie == test_step1->cookie) {
        return true;
    }

    // At this point, we have two steps which have the same handler, but cookies with 
    // different addresses.
    //
    // NOTE: It is gauranteed here that `test_step0->cookie` and `test_step1->cookie` are 
    // both Non-NULL and of the same type. 
    // By the conditions listed in `seq.h`, it is impossible for a test step handler to 
    // both accept a NULL cookie and a Non-NULL cookie. The handler must ALWAYS accept 
    // two cookies of the same type.

    if (test_step0->cookie_impl && test_step0->cookie_impl->equals) {
        return test_step0->cookie_impl->equals(test_step0->cookie, test_step1->cookie);
    }

    return BP_TEST_COMMON_COOKIE_DEFAULT_IMPL.equals(test_step0->cookie, test_step1->cookie);
}

unsigned int bp_test_seq_hash(const bp_test_seq_t *test_seq) {
    unsigned int hv = 23;

    const bp_test_step_t * const *iter = test_seq->steps;

    while (*iter) {
        hv = (hv * 13) + bp_test_step_hash(*(iter++));
    }

    return hv;
}

bool bp_test_seq_equals(const bp_test_seq_t *test_seq0, const bp_test_seq_t *test_seq1) {
    if (test_seq0 == test_seq1) {
        return true;
    }

    // Note that we don't really care about the test sequence (or step) names.

    if (test_seq0->steps == test_seq1->steps) {
        return true; 
    }

    const bp_test_step_t * const *iter0 = test_seq0->steps;
    const bp_test_step_t * const *iter1 = test_seq1->steps;

    while (*iter0 && *iter1) {
        if (!bp_test_step_equals(*(iter0++), *(iter1++))) {
            return false;
        }
    }

    return (!*iter0) && (!*iter1);
}

bool bp_test_pos_next(bp_test_pos_t *pos) {
    if (!(pos->step)) {
        return false;
    }

    pos->step = pos->seq->steps[++(pos->step_index)];
    return pos->step != NULL;
}

/*
bp_test_step_action_t bp_test_step_execute(const bp_test_step_t *step, bp_test_context_t *ctx) {
    if (ctx->impl->on_enter_step) {
        ctx->impl->on_enter_step(ctx, step);
    }

    bp_test_step_action_t result;

    switch (bp_test_context_setjmp(ctx)) {
    case 0: 
        result = step->bp_test_step(ctx, step->cookie);
        break;

    case BP_TEST_STEP_ACTION_CONTINUE:
        result = BP_TEST_STEP_ACTION_CONTINUE;
        break;

    case BP_TEST_STEP_ACTION_EARLY_PASS:
        result = BP_TEST_STEP_ACTION_EARLY_PASS;
        break;

    case BP_TEST_STEP_ACTION_FAIL:
    default:
        result = BP_TEST_STEP_ACTION_FAIL;
        break;
    }

    if (ctx->impl->on_exit_step) {
        ctx->impl->on_exit_step(ctx, step, result);    
    }

    return result;
}
*/



