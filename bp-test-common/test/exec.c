#include "bp-test-common/test/exec.h"
#include "bp-test-common/test/test.h"

static bp_test_step_action_t routine_a(bp_test_context_t *ctx, const void *cookie) {
}

static bp_test_executor_t *(*get_test_executor)(void) = NULL;
static void (*return_test_executor)(bp_test_executor_t *) = NULL;

static bool test_test_executor_single_step(void) {

}

bool suite_executor(const char *suite_name, bp_test_executor_t *(*get_executor)(void),
        void (*return_executor)(bp_test_executor_t *)) {
    get_test_executor = get_executor;
    return_test_executor = return_executor;

    enter_suite(suite_name);
    // Ok, so how do we test this shi exactly?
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
