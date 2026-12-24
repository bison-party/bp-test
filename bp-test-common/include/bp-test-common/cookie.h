#ifndef BP_TEST_COMMON_COOKIE_H
#define BP_TEST_COMMON_COOKIE_H

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h> // Just used for `size_t`.

/**
 * @brief A Test Cookie is just an abstract stateless piece of data which optionally supports 
 * the below behaviors.
 */
typedef struct bp_test_cookie_impl_t {
    /**
     * OPTIONAL
     *
     * @see `bp_test_cookie_to_str`.
     */
    size_t (*to_str)(const void *cookie, size_t n, char *buf);

    /**
     * OPTIONAL
     *
     * @see `bp_test_cookie_hash`.
     */
    unsigned int (*hash)(const void *cookie);

    /**
     * OPTIONAL
     *
     * @see `bp_test_cookie_equals`.
     */
    bool (*equals)(const void *cookie0, const void *cookie1);
} bp_test_cookie_impl_t;

/**
 * @brief The set of default cookie behaviors to use when a cookie implementation (or part
 * of a cookie implenetaiton) is not provided.
 */
extern const bp_test_cookie_impl_t * const BP_TEST_COMMON_COOKIE_DEFAULT_IMPL;

/**
 * @brief Generate a string representation of a cookie.
 *
 * @param[in] cookie    The cookie. Always Non-NULL.
 * @parma[in] impl      The cookie's implementation.
 * @param[in] n         The size of the buffer. This function will write at most `n-1`
 *                      significant characters. This function will write a NULL terminator
 *                      after all significant characters. This function will ALWAYS write
 *                      a NULL terminator, UNLESS `n == 0`. In which case, this function
 *                      should do nothing.
 * @param[out] buf      A buffer of size at least `n`. The string representation of `cookie`
 *                      will be written here. Always Non-NULL.
 * 
 * @return Number of characters written to buf excluding the NULL terminator.
 */
static inline size_t bp_test_cookie_to_str(const void *cookie, const bp_test_cookie_impl_t *impl, size_t n, char *buf) {
    if (impl && impl->to_str) {
        return impl->to_str(cookie, n, buf);
    }
    return BP_TEST_COMMON_COOKIE_DEFAULT_IMPL->to_str(cookie, n, buf);
}

/**
 * @brief Hash function for the cookie.
 *
 * This is an optional function. When not provided, the raw value of `cookie` should be used
 * to generate a hash value for the cookie.
 *
 * @param[in] cookie    The cookie. Always Non-NULL.
 * @param[in] impl      The cookie's implementation.
 *
 * @return A 32-bit hash value derrived from the cookie's semantic value.
 */
static inline unsigned int bp_test_cookie_hash(const void *cookie, const bp_test_cookie_impl_t *impl) {
    if (impl && impl->hash) {
        return impl->hash(cookie);
    }
    return BP_TEST_COMMON_COOKIE_DEFAULT_IMPL->hash(cookie);
}

/**
 * @brief Equality function for the cookie.
 *
 * This is an optional function. When not provided, a raw value comparision of `cookie0` and
 * `cookie1` should be used to determine equality.
 *
 * @param[in] cookie0   A cookie. Always Non-NULL.
 * @param[in] cookie1   Another cookie. Always Non-NULL.
 * @param[in] impl      The cookies' implementation.
 *
 * @return `true` if and only if `cookie0` and `cookie1` are semantically equivelant.
 */
static inline bool bp_test_cookie_equals(const void *cookie0, const void *cookie1, const bp_test_cookie_impl_t *impl) {
    if (impl && impl->equals) {
        return impl->equals(cookie0, cookie1);
    }
    return BP_TEST_COMMON_COOKIE_DEFAULT_IMPL->equals(cookie0, cookie1);
}

#endif
