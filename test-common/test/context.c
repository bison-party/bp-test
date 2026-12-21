#include "test-common/test/context.h"

#include "test-common/test/test.h"
#include "test-common/seq.h"
#include "test-common/context.h"

static bp_test_step_action_t routine_x(bp_test_context_t *ctx, const void *cookie) {
    (void)ctx;
    (void)cookie;
    return BP_TEST_STEP_ACTION_CONTINUE;
}

static const bp_test_step_t STEP_X = {
    .name = "Step X",
    .cookie = NULL,
    .cookie_impl = NULL,
    .routine = routine_x,
};

static bp_test_step_action_t routine_y(bp_test_context_t *ctx, const void *cookie) {
    (void)ctx;
    (void)cookie;
    return BP_TEST_STEP_ACTION_CONTINUE;
}

static const bp_test_step_t STEP_Y = {
    .name = "Step Y",
    .cookie = NULL,
    .cookie_impl = NULL,
    .routine = routine_y,
};

static const bp_test_step_t * const STEPS[] = {
    &STEP_X,
    &STEP_Y,
    NULL
};

static const bp_test_seq_t SEQ = {
    .name = "Seq",
    .steps = STEPS,
};

static bool test_test_context_init_and_pos(void) {
    bp_test_context_t ctx = {0};
    bp_test_context_init(&ctx, NULL, &SEQ);

    TEST_EXPECT_EQ_PTR(&STEP_X, bp_test_context_pos_get(&ctx)->step);
    TEST_EXPECT_EQ_SIZE(0, bp_test_context_pos_get(&ctx)->step_index);

    TEST_EXPECT_EQ_PTR(&STEP_Y, bp_test_context_pos_next(&ctx)->step);
    TEST_EXPECT_EQ_PTR(&STEP_Y, bp_test_context_pos_get(&ctx)->step);

    TEST_ASSERT_FALSE(bp_test_context_pos_next(&ctx));
    TEST_ASSERT_FALSE(bp_test_context_pos_get(&ctx));

    TEST_SUCCEED();
}

static bool test_test_context_map_fuzz(void) {
    bp_test_context_t ctx = {0};
    bp_test_context_init(&ctx, NULL, &SEQ);

    const char *key = "dummy";
    int value = 0;

    TEST_ASSERT_FALSE(bp_test_context_put(&ctx, NULL, &value));
    TEST_ASSERT_FALSE(bp_test_context_put(&ctx, key, NULL));

    TEST_ASSERT_FALSE(bp_test_context_remove(&ctx, NULL));

    TEST_ASSERT_FALSE(bp_test_context_get(&ctx, NULL));

    TEST_SUCCEED();
}

static bool test_test_context_map_put_and_get(void) {
    bp_test_context_t ctx = {0};
    bp_test_context_init(&ctx, NULL, &SEQ);

    /* 
     * We'll create strings "", "a", "aa", "aaa", "aaaa"... up until 'a' 
     * `BP_TEST_COMMON_CTX_MAP - 1` times.
     * This is guarnateed to be enough unqiue strings to exactly fill the map!
     *
     * We'll also store the number of number of 'a's in the string, this will
     * be the value in the map.
     */
    struct {
        char key[BP_TEST_COMMON_CTX_MAP_CAP];
        size_t len;
    } static_kvps[BP_TEST_COMMON_CTX_MAP_CAP];

    /*
     * These will be semantically equivelant keys, just not pointer equivelant!
     */
    char pararllel_keys[BP_TEST_COMMON_CTX_MAP_CAP][BP_TEST_COMMON_CTX_MAP_CAP];

    for (size_t si = 0; si < BP_TEST_COMMON_CTX_MAP_CAP; si++) {
        // Generate the string!
        for (size_t ci = 0; ci < si; ci++) {
            static_kvps[si].key[ci] = 'a';
            pararllel_keys[si][ci] = 'a';
        }
        static_kvps[si].key[si] = '\0';
        static_kvps[si].len = si;

        pararllel_keys[si][si] = '\0';

        // Put it!
        TEST_ASSERT_TRUE(bp_test_context_put(
            &ctx, static_kvps[si].key, &(static_kvps[si].len)
        ));

        // Get it!
        void *val0 = bp_test_context_get(&ctx, static_kvps[si].key);
        TEST_ASSERT_TRUE(val0);

        void *val1 = bp_test_context_get(&ctx, pararllel_keys[si]);
        TEST_ASSERT_TRUE(val1);

        TEST_EXPECT_EQ_PTR(val0, val1);

        TEST_EXPECT_EQ_PTR(&(static_kvps[si].len), val0);
        TEST_EXPECT_EQ_SIZE(si, *(size_t *)val0);
    }

    // With a full map, this should return false!
    size_t dummy_val = 0;
    TEST_ASSERT_FALSE(bp_test_context_put(&ctx, "dummy_key", &dummy_val));
    TEST_ASSERT_FALSE(bp_test_context_get(&ctx, "dummy_key"));

    // Now let's get again after the map is filled up!
    for (size_t si = 0; si < BP_TEST_COMMON_CTX_MAP_CAP; si++) {
        void *val = bp_test_context_get(&ctx, pararllel_keys[si]);

        TEST_EXPECT_EQ_PTR(&(static_kvps[si].len), val);
        TEST_EXPECT_EQ_SIZE(si, *(size_t *)val);
    }

    TEST_SUCCEED();
}

static bool test_test_context_remove(void) {
    bp_test_context_t ctx = {0};
    bp_test_context_init(&ctx, NULL, &SEQ);

    /* Used just like above to store keys and values */
    struct {
        char key[BP_TEST_COMMON_CTX_MAP_CAP];
        char value;
    } static_kvps[BP_TEST_COMMON_CTX_MAP_CAP];

    for (size_t si = 0; si < BP_TEST_COMMON_CTX_MAP_CAP; si++) {
        /*
         * Key scheme will be:
         * "", "b", "cc", "ddd"....
         */
        for (size_t ci = 0; ci < si; ci++) {
            static_kvps[si].key[ci] = 'a' + (si % 26);
        }
        static_kvps[si].key[si] = '\0';
        static_kvps[si].value = 'a' + (si % 26);
        TEST_ASSERT_TRUE(bp_test_context_put(&ctx, static_kvps[si].key, &(static_kvps[si].value)));
    }

    // Ok, now remove every other!

    for (size_t si = 0; si < BP_TEST_COMMON_CTX_MAP_CAP; si += 2) {
        TEST_ASSERT_TRUE(bp_test_context_remove(&ctx, static_kvps[si].key));
        TEST_ASSERT_FALSE(bp_test_context_get(&ctx, static_kvps[si].key));
    }

    // Confirm the originals are still intact!

    for (size_t si = 1; si < BP_TEST_COMMON_CTX_MAP_CAP; si += 2) {
        void *v = bp_test_context_get(&ctx, static_kvps[si].key);
        TEST_ASSERT_TRUE(v);
        TEST_EXPECT_EQ_INT('a' + (si % 26), *(char *)v);
    }

    // Fill the holes again!

    for (size_t si = 0; si < BP_TEST_COMMON_CTX_MAP_CAP; si += 2) {
        for (size_t ci = 0; ci < si; ci++) {
            static_kvps[si].key[ci] = '_';
        }
        static_kvps[si].key[si] = '\0';
        static_kvps[si].value = 'A';
        TEST_ASSERT_TRUE(bp_test_context_put(&ctx, static_kvps[si].key, &(static_kvps[si].value)));
        TEST_ASSERT_TRUE(bp_test_context_get(&ctx, static_kvps[si].key));
    }

    // With a full map, this should return false!
    size_t dummy_val = 0;
    TEST_ASSERT_FALSE(bp_test_context_put(&ctx, "dummy_key", &dummy_val));
    TEST_ASSERT_FALSE(bp_test_context_get(&ctx, "dummy_key"));

    // Alright, final check full check, removing as we go!

    for (size_t si = 0; si < BP_TEST_COMMON_CTX_MAP_CAP; si++) {
        const char *v = bp_test_context_get(&ctx, static_kvps[si].key);
        TEST_ASSERT_TRUE(v);
        TEST_EXPECT_EQ_INT(si % 2 == 0 ? 'A' : 'a' + (si % 26), *v);

        TEST_ASSERT_TRUE(bp_test_context_remove(&ctx, static_kvps[si].key));

        // Some extra sanity checks.
        TEST_ASSERT_FALSE(bp_test_context_get(&ctx, static_kvps[si].key));
        TEST_ASSERT_FALSE(bp_test_context_remove(&ctx, static_kvps[si].key));
    }

    TEST_SUCCEED();
}

static bool test_test_context_map_put_swap(void) {
    // As described in the docs, overwriting a kvp in the map should swap BOTH the key pointer
    // and the value pointer. 

    if (BP_TEST_COMMON_CTX_MAP_CAP == 0) {
        TEST_SUCCEED();
    }

    bp_test_context_t ctx = {0};
    bp_test_context_init(&ctx, NULL, &SEQ);

    char key0[] = "hello";
    int value0 = 0;

    TEST_ASSERT_TRUE(bp_test_context_put(&ctx, key0, &value0));

    char key1[] = "hello";
    int value1 = 1;

    TEST_ASSERT_TRUE(bp_test_context_put(&ctx, key1, &value1));

    // Key 0 should no longer be stored in the map, modifying it is safe!
    key0[0] = '\0';

    void *ptr;

    ptr = bp_test_context_get(&ctx, key1);
    TEST_ASSERT_TRUE(ptr);
    TEST_EXPECT_EQ_PTR(&value1, ptr);

    // Finally, this is just a simple overwrite of just the value pointer!
    TEST_ASSERT_TRUE(bp_test_context_put(&ctx, key1, &value0));
    ptr = bp_test_context_get(&ctx, key1);
    TEST_ASSERT_TRUE(ptr);
    TEST_EXPECT_EQ_PTR(&value0, ptr);

    TEST_SUCCEED();
}

bool suite_context(void) {
    enter_suite("BP Test Common Context");
    RUN_TEST(test_test_context_init_and_pos);
    RUN_TEST(test_test_context_map_fuzz);
    RUN_TEST(test_test_context_map_put_and_get);
    RUN_TEST(test_test_context_remove);
    RUN_TEST(test_test_context_map_put_swap);
    return exit_suite();
}
