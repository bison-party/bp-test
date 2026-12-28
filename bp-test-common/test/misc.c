
#include "bp-test-common/test/misc.h"
#include "bp-test-common/test/test.h"

#include "bp-test-common/misc.h"

#include <limits.h>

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

static const struct { const char *s; size_t n; } STRLEN_CASES[] = {
    { "", 0 },
    { "x", 1 },
    { "abcd", 4 },
    { "0123456789", 10 },
};
static const size_t NUM_STRLEN_CASES = sizeof(STRLEN_CASES) / sizeof(STRLEN_CASES[0]);

static bool test_string_len(void) {
    for (size_t i = 0; i < NUM_STRLEN_CASES; i++) {
        TEST_EXPECT_EQ_SIZE(STRLEN_CASES[i].n, bp_test_string_len(STRLEN_CASES[i].s));
    }

    TEST_SUCCEED();
}

typedef struct { 
    uintmax_t ju; 
    size_t buf_len;
    const char *s; 
} fmtn_uintmax_case_t;

static const fmtn_uintmax_case_t FMTN_UINTMAX_CASES[] = {
    { 1, 2, "1" },
    { 1, 4, "1" },
    { 1, 1, "" },

    { 123, 10, "123" },
    { 123, 4, "123" },
    { 123, 3, "12" },
    { 123, 2, "1" },
    { 123, 1, "" },

    { 123456, 10, "123456" },

    { 0, 1, "" },
    { 0, 2, "0" },

    /* 
     * I wanted to have the MAX value compiled in here too... however, it gets stringified with
     * parens.
     */
};
static const size_t NUM_FMTN_UINTMAX_CASES = sizeof(FMTN_UINTMAX_CASES) / sizeof(FMTN_UINTMAX_CASES[0]);

static bool test_fmtn_uintmax(void) {
    char bigbuf[1024];

    for (size_t i = 0; i < NUM_FMTN_UINTMAX_CASES; i++) {
        const fmtn_uintmax_case_t *c = &FMTN_UINTMAX_CASES[i];

        TEST_ASSERT_TRUE(c->buf_len <= sizeof(bigbuf));

        const unsigned int written = bp_test_fmtn_uintmax(bigbuf, c->buf_len, c->ju); 
        TEST_ASSERT_TRUE(bp_test_string_equals(c->s, bigbuf));
        TEST_EXPECT_EQ_SIZE(bp_test_string_len(c->s), written);
    }

    // An n value of 0 should just return 0 with no other expected behavior!
    TEST_EXPECT_EQ_SIZE(0, bp_test_fmtn_uintmax(bigbuf, 0, 0));

    TEST_SUCCEED();
}

bool suite_misc(void) {
    enter_suite("Misc Helpers");
    RUN_TEST(test_string_equals);
    RUN_TEST(test_string_not_equals);
    RUN_TEST(test_string_len);
    RUN_TEST(test_fmtn_uintmax);
    return exit_suite();
}
