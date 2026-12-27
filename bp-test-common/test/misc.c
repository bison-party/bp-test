
#include "bp-test-common/test/misc.h"
#include "bp-test-common/test/test.h"

#include "bp-test-common/misc.h"

static const char *STREQ_CASES[][2] = {
    {"", ""},
    {"a", "a"},
    {"abc", "abc"},
    {"abc123", "abc123"},
};
static const size_t NUM_STREQ_CASES = sizeof(STREQ_CASES) / sizeof(STREQ_CASES[0]);

static bool test_string_equals(void) {
    for (size_t i = 0; i < NUM_STREQ_CASES; i++) {
        TEST_ASSERT_TRUE(bp_test_string_equals(STREQ_CASES[i][0], STREQ_CASES[i][1]));
    }
    TEST_SUCCEED();
}

static const char *STRNEQ_CASES[][2] = {
    {"", "a"},
    {"a", ""},
    {"", "ab"},
    {"ab", ""},

    {"ab", "a"},
    {"a", "ab"},

    {"a", "b"},
    {"123", "124"},
    {"123", "133"},
};
static const size_t NUM_STRNEQ_CASES = sizeof(STRNEQ_CASES) / sizeof(STRNEQ_CASES[0]);

static bool test_string_not_equals(void) {
    for (size_t i = 0; i < NUM_STRNEQ_CASES; i++) {
        TEST_ASSERT_FALSE(bp_test_string_equals(STRNEQ_CASES[i][0], STRNEQ_CASES[i][1]));
    }
    TEST_SUCCEED();
}

bool suite_misc(void) {
    enter_suite("Misc Helpers");
    RUN_TEST(test_string_equals);
    RUN_TEST(test_string_not_equals);
    return exit_suite();
}
