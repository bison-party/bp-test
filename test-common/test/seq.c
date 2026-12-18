#include "test-common/test/seq.h"

#include "test-common/test/test.h"
#include "test-common/seq.h"

/*
 * Here are three dummy routines that do nothing.
 *
 * The body of a test routine doesn't matter for simple sequence equality and hashing!
 */

static bp_test_step_action_t routine_x(bp_test_context_t *ctx, const void *cookie) {
    (void)ctx;
    (void)cookie;
    return BP_TEST_STEP_ACTION_CONTINUE;
}

static bp_test_step_action_t routine_y(bp_test_context_t *ctx, const void *cookie) {
    (void)ctx;
    (void)cookie;
    return BP_TEST_STEP_ACTION_CONTINUE;
}

static bp_test_step_action_t routine_z(bp_test_context_t *ctx, const void *cookie) {
    (void)ctx;
    (void)cookie;
    return BP_TEST_STEP_ACTION_CONTINUE;
}

static const int COOKIE_R = 1;
static const int COOKIE_S = 459;
static const int COOKIE_T = 1;

static const bp_test_step_t STEP_A = {
    .name = "Step A",
    .cookie = &COOKIE_R,
    .cookie_impl = NULL,
    .routine = routine_x
};

static const bp_test_step_t STEP_B = {
    .name = "Step B",
    .cookie = &COOKIE_T,
    .cookie_impl = NULL,
    .routine = routine_x
};

static const bp_test_step_t STEP_C = {
    .name = "Step C",
    .cookie = &COOKIE_T,
    .cookie_impl = NULL,
    .routine = routine_y
};

static const bp_test_step_t STEP_D = {
    .name = "Step D",
    .cookie = &COOKIE_S,
    .cookie_impl = NULL,
    .routine = routine_y
};

static const bp_test_step_t STEP_E = {
    .name = "Step E",
    .cookie = &COOKIE_R,
    .cookie_impl = NULL,
    .routine = routine_z
};

static const bp_test_step_t STEP_F = {
    .name = "Step F",
    .cookie = &COOKIE_S,
    .cookie_impl = NULL,
    .routine = routine_y
};

static bool test_test_step_equals_and_hash(void) {
    const bp_test_step_t * const pairs[][2] = {
        {&STEP_A, &STEP_A},
        {&STEP_A, &STEP_B},
        {&STEP_B, &STEP_A},
        {&STEP_D, &STEP_F},
    };
    (void)STEP_E;
    (void)STEP_C;

    const size_t num_pairs = sizeof(pairs) / sizeof(pairs[0]);

    for (size_t i = 0; i < num_pairs; i++) {
        const bp_test_step_t *step0 = pairs[i][0];
        const bp_test_step_t *step1 = pairs[i][1];

        TEST_EXPECT_EQ_UINT(bp_test_step_hash(step0), bp_test_step_hash(step1));
        TEST_ASSERT_TRUE(bp_test_step_equals(step0, step1));
    }

    return true;
}

bool suite_seq(void) {
    enter_suite("BP Test Common Sequence");
    RUN_TEST(test_test_step_equals_and_hash);
    return exit_suite();
}
