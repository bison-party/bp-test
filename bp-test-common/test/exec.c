#include "bp-test-common/test/exec.h"
#include "bp-test-common/test/test.h"

bool suite_executor(const char *suite_name, bp_test_executor_t *(*get_executor)(void),
        void (*return_executor)(bp_test_executor_t *)) {
    (void)get_executor;
    (void)return_executor;
    enter_suite(suite_name);
    return exit_suite();
}

bool suite_local_executor(void) {
    return suite_executor("Local Executor", NULL, NULL);
}
