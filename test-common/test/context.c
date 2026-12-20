#include "test-common/test/context.h"

#include "test-common/test/test.h"
#include "test-common/seq.h"
#include "test-common/context.h"

static bp_test_step_action_t routine_x(bp_test_context_t *ctx, const void *cookie) {
    (void)ctx;
    (void)cookie;
    return BP_TEST_STEP_ACTION_CONTINUE;
}

static const bp_test_step_t STEP_X = {
    .name = "Step X",
    .cookie = NULL,
    .cookie_impl = NULL,
    .routine = routine_x,
};

static bp_test_step_action_t routine_y(bp_test_context_t *ctx, const void *cookie) {
    (void)ctx;
    (void)cookie;
    return BP_TEST_STEP_ACTION_CONTINUE;
}

static const bp_test_step_t STEP_Y = {
    .name = "Step Y",
    .cookie = NULL,
    .cookie_impl = NULL,
    .routine = routine_y,
};

static const bp_test_step_t * const STEPS[] = {
    &STEP_X,
    &STEP_Y,
    NULL
};

static const bp_test_seq_t SEQ = {
    .name = "Seq",
    .steps = STEPS,
};

static bool test_test_context_init_and_pos(void) {
    bp_test_context_t ctx = {0};
    bp_test_context_init(&ctx, NULL, &SEQ);

    TEST_EXPECT_EQ_PTR(&STEP_X, bp_test_context_pos_get(&ctx)->step);
    TEST_EXPECT_EQ_SIZE(0, bp_test_context_pos_get(&ctx)->step_index);

    TEST_EXPECT_EQ_PTR(&STEP_Y, bp_test_context_pos_next(&ctx)->step);
    TEST_EXPECT_EQ_PTR(&STEP_Y, bp_test_context_pos_get(&ctx)->step);

    TEST_ASSERT_FALSE(bp_test_context_pos_next(&ctx));
    TEST_ASSERT_FALSE(bp_test_context_pos_get(&ctx));

    TEST_SUCCEED();
}

bool suite_context(void) {
    enter_suite("BP Test Common Context");
    RUN_TEST(test_test_context_init_and_pos);
    return exit_suite();
}
