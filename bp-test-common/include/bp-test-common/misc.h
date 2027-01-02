#ifndef BP_TEST_COMMON_MISC_H
#define BP_TEST_COMMON_MISC_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>

/**
 * @brief Get the parent container of a field.
 *
 * @param ptr           A pointer to a field within a struct.
 * @param parent_type   The type of the parent struct.
 * @param field_name    The name of the field pointed to by ptr withing the parent struct.
 */
#define bp_test_container_of(ptr, parent_type, field_name) \
    (parent_type *)((uintptr_t)(ptr) - offsetof(parent_type, field_name))

/**
 * @brief Helper macro for defining a destructable fat pointer struct version of
 * an arbitrary type.
 *
 * @param type_base     This should be the name of a type excluding the `_t` suffix.
 *
 * For example, `bp_test_typedef_dptr(uint8)` will declare a new structure `uint8_dptr_t`.
 * This type will be a pointer to the given type (`uint8_t` in this case) paired with a 
 * destructor to use!
 *
 * A dptr struct is considered a NULL ptr if its `ptr` field is NULL.
 * Additionally, it's destructor pointer is OPTIONAL.
 *
 * When deleting a dtr, action is only take if both `ptr` and `destroy` are Non-NULL.
 *
 * The intention of this type is to separate lifecycle from abstract interface abilities.
 * Ownership and destructability should not be the concern of functions which just need the
 * core abilities of an interface. If a situation arises where a pointer to an object is owned
 * and/or needs to be destructable, you can use this generated dptr structure to tag on the
 * destructor to use!
 */
#define bp_test_typedef_dptr(type_base) \
typedef struct type_base##_dptr_t type_base##_dptr_t; \
struct type_base##_dptr_t { \
    type_base##_t *ptr; \
    void (*destroy)(type_base##_t *ptr); \
}; \
static inline void type_base##_destroy(type_base##_dptr_t *dptr) { \
    if (dptr->ptr && dptr->destroy) { \
        dptr->destroy(dptr->ptr); \
    } \
}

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
 * @param ju    The uintmax_t to convert.
 *
 * @return  The number of characters written to `buf` excluding the
 *          NULL terminator (which is written!). If the buffer is
 *          not large enough, this writes as many characters as 
 *          possible! (This function never errors out)
 *          Note if `n` is 0, this function does ABSOLUTELY NOTHING,
 *          and returns 0.
 */
size_t bp_test_fmtn_uintmax(char *buf, size_t n, uintmax_t ju);

static inline size_t bp_test_fmtn_uint(char *buf, size_t n, unsigned int u) {
    return bp_test_fmtn_uintmax(buf, n, (uintmax_t)u); 
}

static inline size_t bp_test_fmtn_size(char *buf, size_t n, size_t zu) {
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
 * @param pad_char      if the entirety of the number can be displayed in less than `digits`
 *                      hex digits, then the remaining spaces will be filled with `pad_char`
 *                      when `pad_char` isn't '\0'.
 *                      When `pad_char` is '\0' leading zeroes of `ju` are cut off.
 *                      For example, `bp_test_fmtn_hex(..., 0x101, 2, '\0') => "01"`,
 *                      whereas `bp_test_fmtn_hex(..., 0x001, 2, '\0') => "1"`,
 *                      finally `bp_test_fmtn_hex(..., 0x001, 2, ' ') => " 1"`.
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
size_t bp_test_fmtn_hex(char *buf, size_t n, uintmax_t ju,
        size_t digits, char pad_char);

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
size_t bp_test_fmtn_int(char *buf, size_t n, int d);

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
size_t bp_test_fmtn_str(char *buf, size_t n, const char *s);

/**
 * @brief Generate a formatted string into a buffer of known length!
 *
 * @param buf   The buffer to write the generated string to. Always Non-NULL.
 * @param n     The length of the buffer.
 * @param fmt   The format string. Always Non-NULL.
 * @param vargs The arguments to paste into the output string.
 *
 * @return  The number of characters written to `buf` excluding the
 *          NULL terminator (which is written!). If the buffer is
 *          not large enough, this writes as many characters as 
 *          possible! (This function never errors out)
 *          Note if `n` is 0, this function does ABSOLUTELY NOTHING,
 *          and returns 0.
 * 
 * At this time, only the following format specifiers are supported.
 * - `%%u`  - An `unsigned int`.
 * - `%%d`  - An `int`.
 * - `%%zx` - A `size_t` in hex.
 * - `%%x`  - An `unsigned int` in hex.
 * - `%%p`  - A `void *` in hex.
 * - `%%s`  - A null terminated `const char *` to be copied into the generated string.
 * - `%%`  - The literal `'%%'` character is copied into the generated string.
 *
 * @warning If an invalid format specifier is given, undefined behavior!
 *
 * Hex specifiers `%%zx`, `%%x`, and `%%p` all use lowercase hex characters AND omit the `0x` prefix.
 * These format specifiers also accept zero-pad and width parameters: `%(0?[1-9][0-9]*)?(zx|x|p)`
 *
 * The `[1-9][0-9]*` specifies the width of the generated hex number. No matter the value, the
 * generated hex string will always be width characters. When the given value requires less
 * characters than width, leading spaces are appended. When the given value requires more
 * characters than width, most significant hex digits are truncated!
 *
 * The `0?` argument enables 0-padding when given. If width is specified and padding is needed,
 * then leading zeroes are used instead of spaces. This does nothing when width is not specified!
 *
 * When width is not given (and thus zero-pad is also not given), the resulting string is 
 * just the given value in hex with no padding or truncation.
 *
 * Some hex examples
 *
 * ```
 * "%x", 0x1        => "1"
 * "%2x", 0x1       => " 1"
 *
 * // In this example, the most significant digit is trucated leaving behind just "01".
 * // While the resulting string now starts with a "0", this is slightly different than a
 * // "leading zero" as this digit truly lives between 2 non-zero digits.
 * "%2x", 0x101     => "01"
 *
 * // True "leading zeros" are always left out, unless the 0? parameter is included in the specifer
 * // as seen in this example!
 * "%02x", 0x1      => "01"
 * "%0x", 0x1 // Invalid!
 * ```
 */
size_t bp_test_vfmtn(char *buf, size_t n, const char *fmt, va_list vargs);

/**
 * @see bp_test_vfmtn
 */
size_t bp_test_fmtn(char *buf, size_t n, const char *fmt, ...);

#endif
