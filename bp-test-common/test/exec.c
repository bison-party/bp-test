#include "bp-test-common/test/exec.h"

#include "bp-test-common/test/test.h"

bool suite_exec(const char *suite_name,
        bp_test_executor_t *(*get_executor)(void), 
        void (*return_executor)(bp_test_executor_t *ex)) {
    (void)get_executor;
    (void)return_executor;
    enter_suite(suite_name);
    return exit_suite();
}
