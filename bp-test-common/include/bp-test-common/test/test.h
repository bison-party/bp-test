#ifndef BP_TEST_COMMON_TEST_TEST_H
#define BP_TEST_COMMON_TEST_TEST_H

#include <stdbool.h>
#include <stddef.h>

/*
 * @file test.h is an extremely simpe header only testing tool.
 * It's used to thest the test-common logic itself!
 */

extern int (*__lf)(const char *fmt, ...);
static inline void set_lf(int (*lf)(const char *fmt, ...)) {
    __lf = lf;
}

static const char *__curr_test_name = NULL;
static const char *__curr_suite_name = NULL;
static unsigned int __curr_suite_fails = 0;
static unsigned int __curr_suite_tests = 0;

#define SUITE_LOG(fmt, ...) \
    do { \
        if (__lf) { \
            __lf("[%s] " fmt, __curr_suite_name, ##__VA_ARGS__); \
        } \
    } while (0)

#define TEST_LOG(fmt, ...) \
    do { \
        if (__lf) { \
            __lf("[%s:%s:%u] " fmt, __curr_suite_name, __curr_test_name, __LINE__, ##__VA_ARGS__); \
        } \
    } while (0)

#define TEST_FAIL() \
    return false

#define TEST_SUCCEED() \
    return true

#define TEST_EXPECT_EQ(fmt, typ, exp, act) \
    do { \
        if ((typ)(exp) != (typ)(act)) { \
            TEST_LOG("Expected: " fmt ", Actual: " fmt "\n", (exp), (act)); \
            TEST_FAIL(); \
        } \
    } while (0)

#define TEST_EXPECT_EQ_UINT(exp, act)   TEST_EXPECT_EQ("%u", unsigned int, (exp), (act))
#define TEST_EXPECT_EQ_INT(exp, act)    TEST_EXPECT_EQ("%d", int, (exp), (act))
#define TEST_EXPECT_EQ_SIZE(exp, act)    TEST_EXPECT_EQ("%zu", size_t, (exp), (act))
#define TEST_EXPECT_EQ_PTR(exp, act)    TEST_EXPECT_EQ("%p", const void *, (exp), (act))

#define TEST_ASSERT_TRUE(cond) \
    do { \
        if (!(cond)) { \
            TEST_LOG("Condition failed: %s\n", #cond); \
            TEST_FAIL(); \
        } \
    } while (0)

#define TEST_ASSERT_FALSE(cond) \
    do { \
        if (cond) { \
            TEST_LOG("Condition succeeded unexpectedly: %s\n", #cond); \
            TEST_FAIL(); \
        } \
    } while (0)

static inline void enter_suite(const char *suite_name) {
    __curr_suite_name = suite_name;
    __curr_suite_fails = 0;
    __curr_suite_tests = 0;

    SUITE_LOG("Entering Suite\n");
}

static inline bool run_test(const char *test_name, bool (*test)(void)) {
    __curr_test_name = test_name;
    SUITE_LOG("Entering test: %s\n", __curr_test_name);
    bool test_result = test();
    SUITE_LOG("Exiting test: %s (%s)\n", test_result ? "PASS" : "FAIL", __curr_test_name);

    __curr_suite_tests++;
    if (!test_result) {
        __curr_suite_fails++;
    }

    return test_result;
}

#define RUN_TEST(test) run_test(#test, test)

static inline bool exit_suite(void) {
    if (__curr_suite_fails > 0) {
        SUITE_LOG("%u out of %u test(s) FAILED\n\n", __curr_suite_fails, __curr_suite_tests); 
        return false;
    }

    SUITE_LOG("All %u test(s) PASSED\n\n",  __curr_suite_tests);
    return true;
}

#endif
