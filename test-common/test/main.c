#include "./test.h"

#include <stdio.h>

int main(void) {
    setlogger(printf);

    TEST_LOG("Hello\n");
    return TESTS_RESULT_AS_ERROR_CODE();
}
