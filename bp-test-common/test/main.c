#include "bp-test-common/test/test.h"
#include "bp-test-common/test/seq.h"
#include "bp-test-common/test/context.h"
#include "bp-test-common/test/exec.h"
#include "bp-test-common/test/misc.h"

#include <stdio.h>

int bp_test_vsnprintf(char *buf, size_t n, const char *fmt, va_list vargs) {
    return vsnprintf(buf, n, fmt, vargs);
}

#define TRY_SUITE(suite) \
    do { \
        if (!suite()) { \
            return 1; \
        } \
    } while (0)

int main(void) {
    set_lf(printf);

    bool result = true;

    TRY_SUITE(suite_misc);
    TRY_SUITE(suite_seq);
    TRY_SUITE(suite_context);
    TRY_SUITE(suite_local_executor);

    return result ? 0 : 1;
}
