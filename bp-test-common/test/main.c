#include "bp-test-common/test/test.h"
#include "bp-test-common/test/seq.h"
#include "bp-test-common/test/context.h"
#include "bp-test-common/test/exec.h"

#include <stdio.h>

int bp_test_vsnprintf(char *buf, size_t n, const char *fmt, va_list vargs) {
    return vsnprintf(buf, n, fmt, vargs);
}

int main(void) {
    set_lf(printf);

    bool result = true;

    result &= suite_seq();
    result &= suite_context();
    result &= suite_exec("My Suite", NULL, NULL);

    return result ? 0 : 1;
}
