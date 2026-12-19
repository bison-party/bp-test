#include "test-common/test/test.h"
#include "test-common/test/seq.h"

#include <stdio.h>

int bp_test_vsnprintf(char *buf, size_t n, const char *fmt, va_list vargs) {
    return vsnprintf(buf, n, fmt, vargs);
}

int main(void) {
    set_lf(printf);
    suite_seq();
    return 0;
}
