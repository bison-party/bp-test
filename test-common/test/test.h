#ifndef BP_TEST_COMMON_TEST_TEST_H
#define BP_TEST_COMMON_TEST_TEST_H

#include <stdbool.h>
#include <stddef.h>

/*
 * @file This is header only testing helpers which will be used to test test-common.
 * The definitions in this file are meant to be extremely light weight and primitive.
 */

__attribute__ ((unused)) static bool _tests_result = true;

static int (*_lf)(const char *fmt, ...) = NULL;
static inline void setlogger(int (*lf)(const char *fmd, ...)) {
    _lf = lf;
}

#define TEST_LOG(fmt, ...) \
    do { \
        if (_lf) { \
            _lf(fmt, ##__VA_ARGS__); \
        } \
    } while (0)

#define RUN_TEST(test) \
    do { \
        TEST_LOG("[%s] Entering\n", #test); \
        _tests_result &= test(); \
        TEST_LOG("[%s] %s\n", #test, __res ? "PASS" : "FAIL"); \
    } while (0)

#define TESTS_RESULT_AS_ERROR_CODE() \
    (_tests_result ? 0 : 1)

#endif
