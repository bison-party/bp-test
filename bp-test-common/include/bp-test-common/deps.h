#ifndef BP_TEST_COMMON_DEPS_H
#define BP_TEST_COMMON_DEPS_H

#include <stdlib.h> // just for size_t
#include <stdarg.h>
#include <stdint.h>

/**
 * @brief `vsnprintf` implementation used by bp-test-common.
 *
 * @param[out] buf  A writeable buffer with size at least `n`. Always Non-NULL.
 * @param[in] n     The size of the buffer.
 * @param[in] fmt   The format string to use.
 * @param[in] vargs The variadic args list.
 *
 * @return Number of characters written to `buf` excluding the NULL terminator. On error,
 * a negative value is returned.
 *
 * This should behave like normal `vsnprintf`. However, I learned that the `libc` formatting 
 * functions are allowed to use `malloc` under the hood. This is potentially problematic if
 * working in an environment without `malloc` (Or you are testing `malloc` itself).
 */
extern int bp_test_vsnprintf(char *buf, size_t n, const char *fmt, va_list vargs);

/**
 * @brief Varargs wrapper around `bp_test_vsnprintf`.
 */
int bp_test_snprintf(char *buf, size_t n, const char *fmt, ...);

/**
 * @brief Get the pointer to a parent structure.
 *
 * @param ptr           A pointer to a field within the parent structure.
 * @param field_name    The name of the field within the paren structure.
 * @param parent_type   The type of the parent structure.
 *
 * @return A pointer to the parent structure.
 */
#define bp_test_container_of(ptr, field_name, parent_type) \
    (parent_type *)((uintptr_t)(ptr) - offsetof(parent_type, field_name))

#endif
