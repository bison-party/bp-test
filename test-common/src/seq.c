#include "test-common/seq.h"

unsigned int bp_test_step_hash(const bp_test_step_t *test_step) {
    uintptr_t hv = (uintptr_t)(test_step->routine);

    hv = ((hv >> 16) ^ hv) * 987821;
    hv = ((hv >> 16) ^ hv) * 987869;
    hv = ((hv >> 16) ^ hv);

    unsigned int fhv = (unsigned int)hv;

    if (test_step->cookie) {
        unsigned int cookie_hash = bp_test_cookie_hash(test_step->cookie, test_step->cookie_impl);
        fhv = (31 * fhv) + cookie_hash;
    }

    return fhv;
}

bool bp_test_step_equals(const bp_test_step_t *test_step0, const bp_test_step_t *test_step1) {
    if (test_step0 == test_step1) {
        return true;
    }

    if (test_step0->routine != test_step1->routine) {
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

    return bp_test_cookie_equals(test_step0->cookie, test_step1->cookie, test_step0->cookie_impl);
}

static const bp_test_step_t *_BP_TEST_NO_STEPS[1] = {
    NULL
};
const bp_test_step_t * const *BP_TEST_NO_STEPS = _BP_TEST_NO_STEPS;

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

bool bp_test_pos_has_next(const bp_test_pos_t *pos) {
    if (!(pos->step)) {
        return false;
    }

    return pos->seq->steps[pos->step_index + 1] != NULL;
}
