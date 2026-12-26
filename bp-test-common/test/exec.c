#include "bp-test-common/test/exec.h"
#include "bp-test-common/test/test.h"

static bp_test_executor_t *(*get_test_executor)(void) = NULL;
static void (*return_test_executor)(bp_test_executor_t *) = NULL;

/**
 * @brief This routine is a no-op which always succeeds.
 */
static bp_test_step_action_t routine_always_pass(bp_test_context_t *ctx, const void *cookie) {
    (void)ctx;
    (void)cookie;

    BP_TEST_STEP_CONTINUE();
}

const bp_test_step_t STEP_ALWAYS_PASS = {
    .name = "Always Pass Step",
    .cookie = NULL,
    .cookie_impl = NULL,
    .routine = routine_always_pass,
};

static const struct {
    char *case_name;
    bp_test_step_t steps[16];
    
    size_t exp_final_pos_index;
    bp_test_step_action_t exp_final_result;

    /**
     * @brief Execpted number of log calls during sequence execution.
     */
    size_t exp_log_calls;
} CASES[] = {
    {
        "Always pass, single step",
        { 
            {"Always Pass Step", NULL, NULL, routine_always_pass}, 
            {0} 
        },
        0, BP_TEST_STEP_ACTION_CONTINUE, 0
    }
};
static const size_t NUM_CASES = sizeof(CASES) / sizeof(CASES[0]);

static bool test_test_executor(void) {
    for (size_t ci = 0; ci < NUM_CASES; ci++) {

    }

    const bp_test_step_t *steps[] = { &STEP_ALWAYS_PASS, NULL }; 
    const bp_test_seq_t seq = {
        .name = "Single Step Seq",
        .steps = steps
    };

    bp_test_counting_logger_t clgr = {0};
    bp_test_counting_logger_init(&clgr, NULL);

    bp_test_pos_t final_pos;
    bp_test_step_action_t final_result;

    bp_test_executor_t *ex = get_test_executor();
    TEST_ASSERT_TRUE(ex);


    bp_test_counting_logger_init(&clgr, NULL);
    bp_test_exec(ex, &clgr.lgr, &seq, &final_pos, &final_result);

    // Maybe iterating over a bunch of different sequences would be nice?

    return_test_executor(ex);
     
    TEST_SUCCEED();
}

bool suite_executor(const char *suite_name, bp_test_executor_t *(*get_executor)(void),
        void (*return_executor)(bp_test_executor_t *)) {
    get_test_executor = get_executor;
    return_test_executor = return_executor;

    enter_suite(suite_name);
    RUN_TEST(test_test_executor_single_step);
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
