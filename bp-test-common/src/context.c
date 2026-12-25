
#include "bp-test-common/context.h"

void bp_test_context_init(bp_test_context_t *ctx, bp_test_logger_t *lgr, const bp_test_seq_t *seq) {
    *(bp_test_logger_t **)&(ctx->lgr) = lgr;

    ctx->pos = (bp_test_pos_t) {
        .seq = seq,
        .step = seq->steps[0],
        .step_index = 0
    };

    for (ssize_t i = 0; i < BP_TEST_COMMON_CTX_MAP_CAP; i++) {
        ctx->map[i].key = NULL;
        ctx->map[i].value = NULL;
    }
}

/**
 * @brief Hash a string.
 *
 * @param key   The string to hash. Always Non-NULL.
 *
 * @return The hash value.
 */
static unsigned int bp_test_context_string_hash(const char *key) {
    unsigned int hash = 17;

    for (const char *iter = key; *iter != '\0'; iter++) {
        hash ^= (uint8_t)*iter; 
        hash *= 13;
    }

    return hash;
}

/**
 * @brief Compare two strings for equality.
 *
 * @param key0  One key. Always Non-NULL.
 * @param key1  Another key. Always Non-NULL.
 *
 * @return `true` if and only if the characters of `key0` and `key1` are equal.
 */
static bool bp_test_context_string_equals(const char *key0, const char *key1) {
    if (key0 == key1) {
        return true;
    }

    const char *iter0 = key0;
    const char *iter1 = key1;

    while (*iter0 == *iter1) {
        if (*iter0 == '\0') {
            return true;
        }

        iter0++;
        iter1++;
    }

    return false;
}

/*
 * The test context map will follow a simple linear probing scheme.
 * There will be no tombstones, removing will backwards shift.
 */

/**
 * @brief Lookup a key in the context map.
 *
 * @param ctx   The context. Always Non-NULL.
 * @param key   The key to lookup.
 *
 * @return `i` such that `ctx->map[i] streqs key`. If `key` never appears in the map, then
 * the index of the first empty slot in `key`'s linear chain is returned. If the map is full or 
 * `key` is `NULL`, `BP_TEST_COMMON_CTX_MAP_CAP` is returned.
 */
static ssize_t bp_test_context_find(bp_test_context_t *ctx, const char *key) {
    if (!key) {
        return BP_TEST_COMMON_CTX_MAP_CAP;
    }

    unsigned int key_hash = bp_test_context_string_hash(key);
    ssize_t key_ind = key_hash % BP_TEST_COMMON_CTX_MAP_CAP;

    for (ssize_t i = key_ind; i < BP_TEST_COMMON_CTX_MAP_CAP; i++) {
        const char *slot_key = ctx->map[i].key;

        if (!slot_key || bp_test_context_string_equals(key, slot_key)) {
            return i;
        }
    }

    for (ssize_t i = 0; i < key_ind; i++) {
        const char *slot_key = ctx->map[i].key;

        if (!slot_key || bp_test_context_string_equals(key, slot_key)) {
            return i;
        }
    }

    return BP_TEST_COMMON_CTX_MAP_CAP;
}

bool bp_test_context_put(bp_test_context_t *ctx, const char *key, void *value) {
    if (!key || !value) {
        return false;
    }

    ssize_t key_slot = bp_test_context_find(ctx, key);

    if (key_slot == BP_TEST_COMMON_CTX_MAP_CAP) {
        return false; // Map is full.
    }

    ctx->map[key_slot].key = key;
    ctx->map[key_slot].value = value;

    // Kinda inefficient that we do this calculation in both `bp_test_context_find` and here,
    // but whatever.
    ctx->map[key_slot].ideal_pos = bp_test_context_string_hash(key) % BP_TEST_COMMON_CTX_MAP_CAP;

    return true;
}

/**
 * @brief steps taken to get from index `i` to index `j` walking left to right
 * in a cyclic buffer of size `BP_TEST_COMMON_CTX_MAP_CAP`.
 *
 * @param i `0 <= i < BP_TEST_COMMON_CTX_MAP_CAP` Required!
 * @param j `0 <= j < BP_TEST_COMMON_CTX_MAP_CAP` Required!
 *
 * This is necessary because % in C is not true mathematical modulus.
 *
 * @return Left to right modulus distance from `i` to `j` (mod `BP_TEST_COMMON_CTX_MAP_CAP`).
 */
static ssize_t bp_test_context_map_dist(ssize_t i, ssize_t j) {
    return (j - i + BP_TEST_COMMON_CTX_MAP_CAP) % BP_TEST_COMMON_CTX_MAP_CAP;
}

bool bp_test_context_remove(bp_test_context_t *ctx, const char *key) {
    ssize_t key_slot = bp_test_context_find(ctx, key);

    if (key_slot == BP_TEST_COMMON_CTX_MAP_CAP) {
        return false; // `key` is NULL or (Map is full and `key` never appears)
    }

    if (ctx->map[key_slot].key == NULL) {
        return false; // An empty space is hit before `key` in its corresponding
                      // linear chain.
    }

    // `key` was found at `key_slot`. We must shift!
    ssize_t hole = key_slot;
    ssize_t iter = (key_slot + 1) % BP_TEST_COMMON_CTX_MAP_CAP;

    // Iterate until we hit an empty slot or the starting position.
    while (ctx->map[iter].key && iter != key_slot) {
        const ssize_t dist_from_ideal = bp_test_context_map_dist(
            ctx->map[iter].ideal_pos, iter
        );
        const ssize_t dist_from_hole = bp_test_context_map_dist(
            hole, iter
        );

        // If our ideal position comes before the hole, then the hole must
        // be filled!
        if (dist_from_ideal >= dist_from_hole) {
            ctx->map[hole] = ctx->map[iter];
            hole = iter;
        }

        iter = (iter + 1) % BP_TEST_COMMON_CTX_MAP_CAP;
    }

    // Wait until the very end to actually empty the hole!
    ctx->map[hole].key = NULL;
    ctx->map[hole].value = NULL;

    return true;
}

void *bp_test_context_get(bp_test_context_t *ctx, const char *key) {
    ssize_t key_slot = bp_test_context_find(ctx, key);

    if (key_slot == BP_TEST_COMMON_CTX_MAP_CAP) {
        return NULL; // `key` is NULL or (Map is full and `key` never appears)
    }

    // If `key_slot` is occupied `value` is gauranteed to be Non-NULL.
    // If `key_slot` is empty `value` is gauranteed to be NULL.
    // Thus, we can return value as is here with no checks.

    return ctx->map[key_slot].value;
}

void bp_test_context_leave(bp_test_context_t *ctx, bp_test_step_action_t action) {
    longjmp(ctx->jb, action);
}

void bp_test_context_logf(bp_test_context_t *ctx, bp_test_log_level_t ll, unsigned int line, const char *func, const char *fmt, ...) {
    if (ctx->lgr) {
        char buf[BP_TEST_COMMON_LOGF_BUFFER_CAP];
        va_list vargs;

        va_start(vargs, fmt);
        bp_test_vsnprintf(buf, BP_TEST_COMMON_LOGF_BUFFER_CAP, fmt, vargs);
        va_end(vargs);

        bp_test_logger_log_from_test_step(ctx->lgr, &(ctx->pos),
                ll, line, func, buf);
    }

    if (ll == BP_TEST_LOG_LEVEL_ERROR) {
        bp_test_context_leave(ctx, BP_TEST_STEP_ACTION_FAIL);
    }
}

