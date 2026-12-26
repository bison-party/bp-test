#ifndef BP_TEST_COMMON_MISC_H
#define BP_TEST_COMMON_MISC_H

#include <stdlib.h> // just for size_t
#include <stdarg.h>
#include <stdbool.h>

/**
 * @brief Compare two strings for equality.
 *
 * @param s0  One key. Always Non-NULL.
 * @param s1  Another key. Always Non-NULL.
 *
 * @return `true` if and only if the characters of `s0` and `s1` ar
 */
bool bp_test_string_equals(const char *s0, const char *s1);

/**
 * @brief Generate the string version of an unsigned integer!
 *
 * @param buf   The buffer to write the resulting string to. Always Non-NULL.
 * @param n     The size of the buffer. 
 * @param u     The unsigned integer to convert.
 *
 * @return  The number of characters written to `buf` excluding the
 *          NULL terminator (which is written!). If the buffer is
 *          not large enough, this writes as many characters as 
 *          possible! (This function never errors out)
 *          Note if `n` is 0, this function does ABSOLUTELY NOTHING,
 *          and returns 0.
 */
unsigned int bp_test_fmtn_uint(char *buf, size_t n, unsigned int u);

/**
 * @brief Generate the string version of a signed integer!
 *
 * @param buf   The buffer to write the resulting string to. Always Non-NULL.
 * @param n     The size of the buffer. 
 * @param d     The integer to convert.
 *
 * @return  The number of characters written to `buf` excluding the
 *          NULL terminator (which is written!). If the buffer is
 *          not large enough, this writes as many characters as 
 *          possible! (This function never errors out)
 *          Note if `n` is 0, this function does ABSOLUTELY NOTHING,
 *          and returns 0.
 */
unsigned int bp_test_fmtn_int(char *buf, size_t n, int d);

#endif
