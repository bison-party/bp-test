#include "bp-test-common/misc.h"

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
static unsigned int bp_test_fmtn_uintmax(char *buf, size_t n, uintmax_t ju) {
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
        tmp_buf[num_digits++] = ju % 10;
        ju /= 10;
    }

    size_t written;
    for (written = 0; written < n - 1; written++) {
        buf[written] = tmp_buf[num_digits - 1 - written];
    }

    buf[written] = '\0';

    /* Note that we don't increment the written count after writing the NULL terminator! */

    return written;
}

unsigned int bp_test_fmtn_uint(char *buf, size_t n, unsigned int u) {
    return bp_test_fmtn_uintmax(buf, n, (uintmax_t)u); 
}

unsigned int bp_test_fmtn_size(char *buf, size_t n, size_t zu) {
    return bp_test_fmtn_uintmax(buf, n, (uintmax_t)zu);
}

unsigned int bp_test_fmtn_hex(char *buf, size_t n, uintmax_t ju,
        size_t digits, bool zero_padded) {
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

    if (zero_padded) {
        const size_t leading_zeroes = digits - 1 - digit_index;
        while (written < n - 1 && written < leading_zeroes) {
            buf[written++] = '0';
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

unsigned int bp_test_fmtn_int(char *buf, size_t n, int d) {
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
