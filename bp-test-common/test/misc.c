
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

    { 1000, 5, "1000" },
    { 1000, 4, "100" },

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

        const size_t written = bp_test_fmtn_uintmax(bigbuf, c->buf_len, c->ju); 
        TEST_ASSERT_TRUE(bp_test_string_equals(c->s, bigbuf));
        TEST_EXPECT_EQ_SIZE(bp_test_string_len(c->s), written);
    }

    // An n value of 0 should just return 0 with no other expected behavior!
    TEST_EXPECT_EQ_SIZE(0, bp_test_fmtn_uintmax(bigbuf, 0, 0));

    TEST_SUCCEED();
}

typedef struct {
    size_t n;
    uintmax_t ju;
    size_t digits;
    char pad_char;

    const char *s;
} fmtn_hex_case_t;

static const fmtn_hex_case_t FMTN_HEX_CASES[] = {
    { 1, 0, 8, '\0', "" },
    { 1, 0, 8, '0', "" },

    { 2, 0, 8, '\0', "0" },
    { 2, 0, 8, '0', "0" },
    { 9, 0, 8, '0', "00000000" },

    { 4, 0xa1, 2, '\0', "a1" },
    { 4, 0xa1, 4, '\0', "a1" },

    /* NOTE that in this case characters are truncated from the right side of the number! */
    { 4, 0xa1, 4, '0', "00a" },
    { 4, 0x10a1, 8, '\0', "10a" },

    { 100, 0x10a1, 3, '\0', "0a1" },
    { 100, 0xa1, 3, '\0', "a1" },

    { 100, 0xa123bcda, 8, '\0', "a123bcda" },
    { 100, 0xa123bcda, 10, '0', "00a123bcda" },

    { 4, 0x1, 8, '0', "000" },

    { 4, 0x1, 3, ' ', "  1" },
};
static const size_t  NUM_FMTN_HEX_CASES = sizeof(FMTN_HEX_CASES) / sizeof(FMTN_HEX_CASES[0]);

static bool test_fmtn_hex(void) {
    char bigbuf[1024];

    for (size_t i = 0; i < NUM_FMTN_HEX_CASES; i++) {
        const fmtn_hex_case_t *c = &FMTN_HEX_CASES[i];

        TEST_ASSERT_TRUE(c->n <= sizeof(bigbuf));
        const unsigned written = bp_test_fmtn_hex(bigbuf, c->n, c->ju, c->digits, c->pad_char);
        TEST_ASSERT_TRUE(bp_test_string_equals(c->s, bigbuf));
        TEST_EXPECT_EQ_SIZE(bp_test_string_len(c->s), written);
    }

    // An n value of 0 should just return 0 with no other expected behavior!
    TEST_EXPECT_EQ_SIZE(0, bp_test_fmtn_hex(bigbuf, 0, 0, 0, false));

    TEST_SUCCEED();
}

typedef struct {
    size_t n;
    int d;

    const char *s;
} fmtn_int_case_t;
static const fmtn_int_case_t FMTN_INT_CASES[] = {
    { 1, 0, "" },
    { 1, 1, "" },
    { 1, -1, "" },

    { 2, 0, "0" },
    { 2, 1, "1" },

    { 3, -1, "-1" },
    { 2, -1, "-" },

    { 6, -123, "-123" },
    { 5, -123, "-123" },
    { 3, -123, "-1" },
    { 2, -123, "-" },

    { 10, 2456, "2456" },
    { 5, 2456, "2456" },
    { 4, 2456, "245" },
};
static const size_t NUM_FMTN_INT_CASES = sizeof(FMTN_INT_CASES) / sizeof(FMTN_INT_CASES[0]);

static bool test_fmtn_int(void) {
    char bigbuf[1024];

    for (size_t i = 0; i < NUM_FMTN_INT_CASES; i++) {
        const fmtn_int_case_t *c = &FMTN_INT_CASES[i];

        TEST_ASSERT_TRUE(c->n <= sizeof(bigbuf));
        const unsigned written =  bp_test_fmtn_int(bigbuf, c->n, c->d);
        TEST_ASSERT_TRUE(bp_test_string_equals(c->s, bigbuf));
        TEST_EXPECT_EQ_SIZE(bp_test_string_len(c->s), written);
    }

    // An n value of 0 should just return 0 with no other expected behavior!
    TEST_EXPECT_EQ_SIZE(0, bp_test_fmtn_int(bigbuf, 0, 0));

    TEST_SUCCEED();
}

typedef struct {
    size_t n;
    const char *s;

    const char *exp;
} fmtn_str_case_t;

static const fmtn_str_case_t FMTN_STR_CASES[] = {
    { 1, "s", "" },
    { 2, "s", "s" },
    { 3, "s", "s" },

    { 3, "", "" },

    { 3, "abc", "ab" },
    { 10, "abc", "abc" },
    { 4, "abc", "abc" },
};
static const size_t NUM_FMTN_STR_CASES = sizeof(FMTN_STR_CASES) / sizeof(FMTN_STR_CASES[0]);

static bool test_fmtn_str(void) {
    char bigbuf[1024];

    for (size_t i = 0; i < NUM_FMTN_STR_CASES; i++) {
        const fmtn_str_case_t *c = &FMTN_STR_CASES[i];

        TEST_ASSERT_TRUE(c->n <= sizeof(bigbuf));
        const unsigned written =  bp_test_fmtn_str(bigbuf, c->n, c->s);
        TEST_ASSERT_TRUE(bp_test_string_equals(c->exp, bigbuf));
        TEST_EXPECT_EQ_SIZE(bp_test_string_len(c->exp), written);
    }

    // An n value of 0 should just return 0 with no other expected behavior!
    TEST_EXPECT_EQ_SIZE(0, bp_test_fmtn_str(bigbuf, 0, "dummy"));

    TEST_SUCCEED();
}

#define TRY_FMTN(expected, buf, n, fmt,...) \
    do { \
        size_t __written = bp_test_fmtn(buf, n, fmt, ##__VA_ARGS__); \
        TEST_LOG("%s\n", buf); \
        TEST_ASSERT_TRUE(bp_test_string_equals(expected, buf)); \
        TEST_EXPECT_EQ_SIZE(bp_test_string_len(expected), __written); \
    } while (0)

static bool test_vfmtn(void) {
    char bigbuf[1024];

    TRY_FMTN("hello", bigbuf, 100, "hello");

    TRY_FMTN("100", bigbuf, 100, "%u", 100);
    TRY_FMTN(" 10", bigbuf, 4, " %u ", 100);
    TRY_FMTN("-10 15:", bigbuf, 8, "%d %u:cutoff", -10, 15);

    // Some hex cases:
    TRY_FMTN("%zx = 0x1a", bigbuf, 100, "%%zx = 0x%zx", 0x1A);
    TRY_FMTN("000000000000aaa", bigbuf, 16, "%016x", 0xaaaa);
    TRY_FMTN("Pointer = 0x    abcd", bigbuf, 100, "%s = 0x%8p", "Pointer", 0xabcd);
    TRY_FMTN("cdef", bigbuf, 8, "%4x", 0xabcdef);
    TRY_FMTN("cde", bigbuf, 4, "%4x", 0xabcdef);
    TRY_FMTN("0x1010 = 0x001010", bigbuf, 100, "0x%0x = 0x%06zx", 0x1010, 0x1010);
    TRY_FMTN("%123", bigbuf, 5, "%%%0x%01zx%u%zx", 0x1, 0x2, 3, 0x10);
    TRY_FMTN("a abayeabc abcd", bigbuf, 100, "%p %p%s%p %p", 0xa, 0xab, "aye", 0xabc, 0xabcd);

    // some edge cases.
    TRY_FMTN("", bigbuf, 1, " %s", "hello"); 
    TRY_FMTN("", bigbuf, 1, "%s", "hello"); 
    TRY_FMTN("", bigbuf, 1, ""); 
    TRY_FMTN("", bigbuf, 1, " "); 
    TRY_FMTN("%", bigbuf, 2, "%%%%"); 

    TEST_EXPECT_EQ_SIZE(0, bp_test_fmtn(bigbuf, 0, ""));

    TEST_SUCCEED();
}

bool suite_misc(void) {
    enter_suite("Misc Helpers");
    RUN_TEST(test_string_equals);
    RUN_TEST(test_string_not_equals);
    RUN_TEST(test_string_len);
    RUN_TEST(test_fmtn_uintmax);
    RUN_TEST(test_fmtn_hex);
    RUN_TEST(test_fmtn_int);
    RUN_TEST(test_fmtn_str);
    RUN_TEST(test_vfmtn);
    return exit_suite();
}
