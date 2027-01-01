#include "bp-test-common/test/exec.h"
#include "bp-test-common/test/test.h"

static bp_test_executor_t *(*get_test_executor)(void) = NULL;
static void (*return_test_executor)(bp_test_executor_t *) = NULL;

/**
 * @brief This routine is a no-op which always succeeds.
 *
 * It also logs one time and uses the vanilla exit strategy of just returning an action code.
 */
static bp_test_step_action_t routine_always_pass(bp_test_context_t *ctx, const void *cookie) {
    (void)ctx;
    (void)cookie;

    BP_TEST_INFO(ctx, "Hello");

    return BP_TEST_STEP_ACTION_CONTINUE;
}

/**
 * @brief This routine uses the context leave function with the early pass action.
 */
static bp_test_step_action_t routine_early_pass(bp_test_context_t *ctx, const void *cookie) {
    (void)cookie;

    bp_test_context_early_pass(ctx);

    // Should never make it here.
    return BP_TEST_STEP_ACTION_FAIL;
}

/*
 * Here are some static cookie for convenience.
 */

static const int INT_COOKIE_0 = 0;
static const int INT_COOKIE_1 = 1;
static const int INT_COOKIE_2 = 2;

/**
 * @brief This fails when cookie is NULL or when it doesn't equal 1!
 *
 * This will log 1 message on failure.
 */
static bp_test_step_action_t routine_expect_integer_cookie(bp_test_context_t *ctx, const void *cookie) {
    BP_TEST_ASSERT_NON_NULL(ctx, cookie);
    BP_TEST_EXPECT_EQ_INT(ctx, 1, *(const int *)cookie);

    return BP_TEST_STEP_ACTION_CONTINUE;
}

static int context_value;

/**
 * @brief This will put `context_value` into the context with key "value".
 *
 * It resets `context_value` to 0.
 */
static bp_test_step_action_t routine_context_init(bp_test_context_t *ctx, const void *cookie) {
    (void)cookie;

    BP_TEST_ASSERT_IS_NULL(ctx, bp_test_context_get(ctx, "value"));

    context_value = 0;
    BP_TEST_ASSERT(ctx, bp_test_context_put(ctx, "value", &context_value));

    return BP_TEST_STEP_ACTION_CONTINUE;
}

/**
 * @brief This will search for "value" in the context map. If found, it will increment its value.
 */
static bp_test_step_action_t routine_context_modify(bp_test_context_t *ctx, const void *cookie) {
    (void)cookie;

    int *value = (int *)bp_test_context_get(ctx, "value");
    BP_TEST_ASSERT_NON_NULL(ctx, value);
    (*value)++;

    return BP_TEST_STEP_ACTION_CONTINUE;
}

/**
 * @brief This will search for "value" in the context map. Confirm its value matches what the 
 * cookie points to. Then return "value" from the context map.
 */
static bp_test_step_action_t routine_context_deinit(bp_test_context_t *ctx, const void *cookie) {
    int *value = (int *)bp_test_context_get(ctx, "value");
    BP_TEST_ASSERT_NON_NULL(ctx, value);

    BP_TEST_ASSERT_NON_NULL(ctx, cookie);
    BP_TEST_EXPECT_EQ_INT(ctx, *(const int *)cookie, *value);

    BP_TEST_ASSERT(ctx, bp_test_context_remove(ctx, "value"));

    return BP_TEST_STEP_ACTION_CONTINUE;
}

/** 
 * @brief Just log 100 times.
 */
static bp_test_step_action_t routine_log_many(bp_test_context_t *ctx, const void *cookie) {
    (void)cookie;
    for (size_t i = 0; i < 100; i++) {
        BP_TEST_WARN(ctx, "Warning message! (%zu)", i);
    }
    return BP_TEST_STEP_ACTION_CONTINUE;
}

#define TEST_EXEC_SUPPORTED_STEPS 16

typedef struct exec_seq_case_t {
    char *case_name;
    bp_test_step_t steps[TEST_EXEC_SUPPORTED_STEPS];
    
    size_t exp_final_pos_index;
    bp_test_step_action_t exp_final_result;

    /**
     * @brief Execpted number of log calls during sequence execution.
     */
    size_t exp_log_calls;
} exec_seq_case_t;

static const exec_seq_case_t CASES[] = {
    {
        "Always pass, single step",
        { 
            {"Always Pass Step", NULL, NULL, routine_always_pass}, 
            {0} 
        },
        0, BP_TEST_STEP_ACTION_CONTINUE, 1
    },
    {
        "Always pass, double step",
        {

            {"Always Pass Step", NULL, NULL, routine_always_pass}, 
            {"Always Pass Step", NULL, NULL, routine_always_pass}, 
            {0} 
        },
        1, BP_TEST_STEP_ACTION_CONTINUE, 2
    },
    {
        "Early pass",
        {
            {"Always Pass Step", NULL, NULL, routine_always_pass}, 
            {"Early Pass Step", NULL, NULL, routine_early_pass}, 
            {"Always Pass Step", NULL, NULL, routine_always_pass}, 
            {0} 
        },
        1, BP_TEST_STEP_ACTION_EARLY_PASS, 1
    },
    {
        "Simple cookie pass",
        {

            {"Simple cookie pass", &INT_COOKIE_1, NULL, routine_expect_integer_cookie}, 
            {0} 
        },
        0, BP_TEST_STEP_ACTION_CONTINUE, 0
    },
    {
        "Simple cookie fail",
        {
            {"Always Pass Step", NULL, NULL, routine_always_pass}, 
            {"Simple cookie fail", &INT_COOKIE_0, NULL, routine_expect_integer_cookie}, 
            {"Always Pass Step", NULL, NULL, routine_always_pass}, 
            {0} 
        },
        1, BP_TEST_STEP_ACTION_FAIL, 2
    },
    {
        "Basic map usage",
        {
            {"Place value", NULL, NULL, routine_context_init}, 
            {"Increment value", NULL, NULL, routine_context_modify}, 
            {"Increment value", NULL, NULL, routine_context_modify}, 
            {"Confirm value", &INT_COOKIE_2, NULL, routine_context_deinit}, 

            {"Place value", NULL, NULL, routine_context_init}, 
            {"Increment value", NULL, NULL, routine_context_modify}, 
            {"Confirm value", &INT_COOKIE_1, NULL, routine_context_deinit}, 
            {0} 
        },
        6, BP_TEST_STEP_ACTION_CONTINUE, 0
    },
    {
        "Basic map failure",
        {
            {"Place value", NULL, NULL, routine_context_init}, 
            {"Increment value", NULL, NULL, routine_context_modify}, 
            {"Increment value", NULL, NULL, routine_context_modify}, 
            {"Place value", NULL, NULL, routine_context_init}, 
            {0} 
        },
        3, BP_TEST_STEP_ACTION_FAIL, 1
    },
    {
        "Log many",
        { 
            {"Log many", NULL, NULL, routine_log_many}, 
            {0} 
        },
        0, BP_TEST_STEP_ACTION_CONTINUE, 100
    },
};
static const size_t NUM_CASES = sizeof(CASES) / sizeof(CASES[0]);

/**
 * @brief The index of the case run by `test_test_executor_case`.
 */
static size_t case_index = 0;

static bool test_test_executor_case(void) {
    TEST_ASSERT_TRUE(case_index < NUM_CASES);

    const exec_seq_case_t *c = &CASES[case_index];

    // Alright now we need to construct the sequence.
    const bp_test_step_t *test_steps[TEST_EXEC_SUPPORTED_STEPS];
    for (size_t si = 0; ; si++) {
        if (c->steps[si].name) {
            test_steps[si] = &(c->steps[si]);
        } else {
            test_steps[si] = NULL;
            break;
        }
    }

    const bp_test_seq_t test_seq = {
        .name = c->case_name,
        .steps = test_steps
    };

    // Now execute the sequence.

    bp_test_counting_logger_t clgr = {0};
    bp_test_counting_logger_init(&clgr, BP_TEST_NOOP_LOGGER_DPTR);

    bp_test_pos_t final_pos;
    bp_test_step_action_t final_result;

    TEST_LOG("Testing sequence \"%s\"\n", c->case_name);

    bp_test_executor_t *ex = get_test_executor();
    TEST_ASSERT_TRUE(ex);

    bool ret_val = bp_test_exec(ex, &clgr.lgr, &test_seq, &final_pos, &final_result);

    TEST_EXPECT_EQ_UINT(c->exp_final_pos_index, final_pos.step_index);
    TEST_EXPECT_EQ_PTR(test_steps[c->exp_final_pos_index], final_pos.step);
    TEST_EXPECT_EQ_UINT(c->exp_final_result, final_result);

    if (bp_test_step_action_is_pass(final_result)) {
        TEST_ASSERT_TRUE(ret_val);
    } else {
        TEST_ASSERT_FALSE(ret_val);
    }

    TEST_EXPECT_EQ_SIZE(1, clgr.num_seqs_entered);
    TEST_EXPECT_EQ_SIZE(c->exp_final_pos_index + 1, clgr.num_steps_entered);
    TEST_EXPECT_EQ_SIZE(c->exp_log_calls, clgr.num_log_calls);
    TEST_EXPECT_EQ_SIZE(c->exp_final_pos_index + 1, clgr.num_steps_exited);
    TEST_EXPECT_EQ_SIZE(1, clgr.num_seqs_exited);

    return_test_executor(ex);
    bp_test_counting_logger_deinit(&clgr);

    TEST_SUCCEED();
}

bool suite_executor(const char *suite_name, bp_test_executor_t *(*get_executor)(void),
        void (*return_executor)(bp_test_executor_t *)) {
    get_test_executor = get_executor;
    return_test_executor = return_executor;

    enter_suite(suite_name);

    for (case_index = 0; case_index < NUM_CASES; case_index++) {
        RUN_TEST(test_test_executor_case);
    }

    return exit_suite();
}

/**
 * @brief This will be the executor used during each test within `suite_local_executor`.
 */
static bp_test_local_executor_t local_executor;

static bp_test_executor_t *get_local_executor(void) {
    bp_test_local_executor_init(&local_executor);
    return &local_executor.ex;
}

static void return_local_executor(bp_test_executor_t *ex) {
    (void)ex;

    // Local executors are stateless and require no deinitialization!
}

bool suite_local_executor(void) {
    return suite_executor("Local Executor", get_local_executor, return_local_executor);
}
