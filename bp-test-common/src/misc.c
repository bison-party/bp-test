#include "bp-test-common/misc.h"
#include <limits.h>

bool bp_test_string_equals(const char *s0, const char *s1) {
    if (s0 == s1) {
        return true;
    }

    const char *iter0 = s0;
    const char *iter1 = s1;

    while (*iter0 == *iter1) {
        if (*iter0 == '\0') {
            return true;
        }

        iter0++;
        iter1++;
    }

    return false;
}

size_t bp_test_string_len(const char *s) {
    const char *iter = s;

    while (*iter != '\0') {
        iter++;
    }

    return (size_t)((uintptr_t)iter - (uintptr_t)s);
}

size_t bp_test_fmtn_uintmax(char *buf, size_t n, uintmax_t ju) {
    if (n == 0) {
        return 0;
    }

    /*
     * (integer divide by 3) + 1 is an easy way to get an upper bound of how many
     * decimal digits are needed given a large binary value!
     *
     * This will NOT contain a NULL terminator.
     */
    char tmp_buf[((sizeof(uintmax_t) * 8) / 3) + 1];

    size_t num_digits = 0;

    if (ju == 0) {
        tmp_buf[0] = '0'; 
        num_digits = 1;
    }

    while (ju != 0) {
        tmp_buf[num_digits++] = '0' + (ju % 10);
        ju /= 10;
    }

    size_t digits_to_write = num_digits;
    if (num_digits > n - 1) {
        digits_to_write = n - 1;
    }

    for (size_t written = 0; written < digits_to_write; written++) {
        buf[written] = tmp_buf[num_digits - 1 - written];
    }

    buf[digits_to_write] = '\0';

    /* Note that we don't increment the written count after writing the NULL terminator! */

    return digits_to_write;
}

size_t bp_test_fmtn_hex(char *buf, size_t n, uintmax_t ju,
        size_t digits, char pad_char) {
    if (n == 0) {
        return 0;
    }

    if (digits == 0) {
        buf[0] = '\0';
        return 0;
    }

    // From this point further, n > 0 AND digits > 0

    // Start by finding the first non-zero hex digit! (Inclusive index)
    size_t digit_index = (sizeof(uintmax_t) * 2) - 1; // (2 hex digits per byte)
    while ((ju & (UINTMAX_C(0xF) << (digit_index * 4))) == 0 && digit_index > 0) {
        digit_index--;
    }

    if (digit_index > digits - 1) {
        digit_index = digits - 1;
    }

    size_t written = 0;

    if (pad_char != '\0') {
        const size_t leading_zeroes = digits - 1 - digit_index;
        while (written < n - 1 && written < leading_zeroes) {
            buf[written++] = pad_char;
        }
    }
    
    while (written < n - 1) {
        uint8_t digit = (ju & (UINTMAX_C(0xF) << (digit_index * 4))) >> (digit_index * 4);
        buf[written++] = digit < 10 ? '0' + digit : 'a' + (digit - 10);
        
        if (digit_index == 0) {
            break;
        }

        digit_index--;
    }

    buf[written] = '\0';

    return written;
}

size_t bp_test_fmtn_int(char *buf, size_t n, int d) {
    if (n == 0) {
        return 0;
    }

    if (d >= 0) {
        return bp_test_fmtn_uint(buf, n, (unsigned int)d);
    }

    /* Negative case! */

    /* If no room for minus sign, quit early */
    if (n == 1) {
        buf[0] ='\0';
        return 0;
    }

    /* (d < 0 and n > 1) */
    
    buf[0] = '-';

    /*
     * Pretty cool point about C here. 
     *
     * Unsigned integers adhere to modular math in the C standard, whereas
     * signed integers do not! If we use the bitwise operation of (~x + 1)
     * -INT_MIN actually makes sense. However, the C standard doesn't gaurantee
     * this is how signed integers negate! 
     *
     * Its very likely that under the hood `(unsigned int)-d` and `-(unsigned int)d`
     * perform the same operations. However, we must convert to `unsigned int` first
     * to adhere to the C standard!
     */
    unsigned int u = -(unsigned int)d;

    /* We add 1 because we already wrote the '-' sign */
    return bp_test_fmtn_uint(buf + 1, n - 1, u) + 1;
}

size_t bp_test_fmtn_str(char *buf, size_t n, const char *s) {
    if (n == 0) {
        return 0;
    }

    size_t written;
    for (written = 0; s[written] && written < n - 1; written++) {
        buf[written] = s[written];
    }

    buf[written] = '\0';

    return written;
}

#if UINTPTR_MAX > UINTMAX_MAX
#error "String formatting assumes uintptr_t can fit into a uintmax_t"
#endif

/**
 * @brief Helper for `bp_test_vfmtn`. 
 *
 * @param buf       The buffer to write to. Always non-null.
 * @param n         The size of the buffer in bytes.
 *
 * @param fmt_iter[in,out]  A reference to an iterator over the format string. Always Non-NULL.
 *                          It is assumed that when this function is called `*fmt_iter` is a 
 *                          pointer which points to the first character AFTER a `'%'`.
 *                          
 * @param vargs     variadic list to source args from.
 *
 * @return  Number of characters written to `buf` excluding the NT (which is written). 
 *          `*fmt_iter` is advanced past all format specifier characters!
 *          
 * __NOTE__ This function supports format specifiers outlined in `bp_test_vfmtn`'s docstring.
 *
 * Does nothing when `n == 0`.
 *
 * You should assume that an unknown format specifier results in undefined behavior!
 * (This function will likely consumes format specifier characters, then exit without writing
 * anything to `buf`)
 */
static size_t bp_test_vfmtn_specifier(char *buf, size_t n, const char **fmt_iter, va_list vargs) {
    if (n == 0) {
        return 0;
    }

    char lah = **fmt_iter;

    switch (lah) {
    case 'u':
        (*fmt_iter)++;
        return bp_test_fmtn_uint(buf, n, va_arg(vargs, unsigned int));
    case 'd':
        (*fmt_iter)++;
        return bp_test_fmtn_int(buf, n, va_arg(vargs, int));
    case 's':
        (*fmt_iter)++;
        return bp_test_fmtn_str(buf, n, va_arg(vargs, const char *));
    case '%':
        (*fmt_iter)++;
        return bp_test_fmtn_str(buf, n, "%");
    default:
        break;
    }

    // Here we have hex specifiers!
    
    char pad_character = '\0';
    if (lah == '0') {
        pad_character = '0';

        (*fmt_iter)++;
        lah = **fmt_iter;
    }
    
    size_t digits = 0;
    if ('1' <= lah && lah <= '9') {
        while ('0' <= lah && lah <= '9') {
            digits *= 10;
            digits += (size_t)(lah - '0');

            (*fmt_iter)++;
            lah = **fmt_iter;
        }

        // When a width is specified, padding will always be applied!
        if (pad_character == '\0') {
            pad_character = ' ';
        }
    } else {
        // When no width is given, padding character is always ignored!
        pad_character = '\0';
    }

    switch (lah) {
    case 'z':
        (*fmt_iter)++;
        lah = **fmt_iter; 

        if (lah == 'x') {
            (*fmt_iter)++;
            return bp_test_fmtn_hex(buf, n, va_arg(vargs, size_t),
                    digits > 0 ? digits : sizeof(size_t) * 2, pad_character);
        }

        break;

    case 'x':
        (*fmt_iter)++;
        return bp_test_fmtn_hex(buf, n, va_arg(vargs, unsigned int), 
                digits > 0 ? digits : sizeof(unsigned int) * 2, pad_character);

    case 'p':
        (*fmt_iter)++;
        return bp_test_fmtn_hex(buf, n, (uintmax_t)va_arg(vargs, const void *), 
                digits > 0 ? digits : sizeof(const void *) * 2, pad_character);
    }

    // This is the final fall through case, maybe formating characters were consumed, maybe they
    // weren't. Just write out NT, and exit.
    buf[0] = '\0';
    return 0;
}

size_t bp_test_vfmtn(char *buf, size_t n, const char *fmt, va_list vargs) {
    if (n == 0) {
        return 0;
    }

    const char *fmt_iter = fmt;
    size_t written = 0;
    char lah;

    while (written < n - 1 && (lah = *fmt_iter) != '\0') {
        fmt_iter++; // consume non-null look ahead always!

        if (lah != '%') {
            buf[written++] = lah;
        } else {
            written += bp_test_vfmtn_specifier(buf + written, n - written, &fmt_iter, vargs);
        }
    }

    buf[written] = '\0';

    return written;
}

size_t bp_test_fmtn(char *buf, size_t n, const char *fmt, ...) {
    va_list vargs;
    size_t written;

    va_start(vargs, fmt);
    written = bp_test_vfmtn(buf, n, fmt, vargs);
    va_end(vargs);

    return written;
}
