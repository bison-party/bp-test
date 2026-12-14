#include "test-common/test/test.h"

#include <stdio.h>

int main(void) {
    set_lf(printf);
    enter_suite("My Suite"); 
    exit_suite();

    return 0;
}
