#ifndef BP_TEST_COMMON_MISC_H
#define BP_TEST_COMMON_MISC_H

#include <stdlib.h> // just for size_t
#include <stdarg.h>
#include <stdbool.h>
#include <inttypes.h>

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
 * @brief Compute the length of a Null Terminated string.
 * 
 * @param s The string. Always Non-NULL.
 *
 * @return The number of characters in `s` excluding the null terminator.
 */
size_t bp_test_string_len(const char *s);

/**
 * @brief Generate the string version of a uintmax_t!
 *
 * @param buf   The buffer to write the resulting string to. Always Non-NULL.
 * @param n     The size of the buffer. 
 * @param zu    The uintmax_t to convert.
 *
 * @return  The number of characters written to `buf` excluding the
 *          NULL terminator (which is written!). If the buffer is
 *          not large enough, this writes as many characters as 
 *          possible! (This function never errors out)
 *          Note if `n` is 0, this function does ABSOLUTELY NOTHING,
 *          and returns 0.
 */
unsigned int bp_test_fmtn_uintmax(char *buf, size_t n, uintmax_t ju);

static inline unsigned int bp_test_fmtn_uint(char *buf, size_t n, unsigned int u) {
    return bp_test_fmtn_uintmax(buf, n, (uintmax_t)u); 
}

static inline unsigned int bp_test_fmtn_size(char *buf, size_t n, size_t zu) {
    return bp_test_fmtn_uintmax(buf, n, (uintmax_t)zu);
}

/**
 * @brief   Generate the string version of a uintmax_t in hex! This DOES NOT include the 
 *          "0x" prefix. Hex characters are lowercase.
 *
 * @param buf           The buffer to write the resulting string to. Always Non-NULL.
 * @param n             The size of the buffer. 
 * @param ju            The uintmax_t to convert.
 * @param digits        The maximum number of digits to display.
 *                      __NOTE__ that least significant digits are displayed first. The most
 *                      significant digits which exceed the limit are omitted!
 * @param zero_padded   if the entirety of the number can be displayed in less than `digits`
 *                      hex digits, then the remaining spaces will be filled with '0''s when this is
 *                      specified. NOTE that typically 0s are omitted UNLESS a significant
 *                      digit was cut off.
 *                      For example, `bp_test_fmtn_hex(..., 0x101, 2, false) => "01"`,
 *                      whereas `bp_test_fmtn_hex(..., 0x001, 2, false) => "1"`,
 *                      finally `bp_test_fmtn_hex(..., 0x001, 2, true) => "01"`.
 *                      Also, note that this cutoff behavior is completely independed to the `n`
 *                      parameter. `n` knows nothing of most-significant vs least-significant 
 *                      digits. It always truncates off the end of the generated string.
 *
 * @return  The number of characters written to `buf` excluding the
 *          NULL terminator (which is written!). If the buffer is
 *          not large enough, this writes as many characters as 
 *          possible! (This function never errors out)
 *          Note if `n` is 0, this function does ABSOLUTELY NOTHING,
 *          and returns 0.
 */
unsigned int bp_test_fmtn_hex(char *buf, size_t n, uintmax_t ju,
        size_t digits, bool zero_padded);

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

/**
 * @brief Copy a string into a buffer of length `n`.
 *
 * @param buf   The buffer to copy into. Always Non-NULL.
 * @param n     The size of the buffer.
 * @param s     The null termintaed string to copy. Always Non-NULL.
 *
 * @return  The number of characters written to `buf` excluding the
 *          NULL terminator (which is written!). If the buffer is
 *          not large enough, this writes as many characters as 
 *          possible! (This function never errors out)
 *          Note if `n` is 0, this function does ABSOLUTELY NOTHING,
 *          and returns 0.
 */
unsigned int bp_test_fmtn_str(char *buf, size_t n, const char *s);

#endif
