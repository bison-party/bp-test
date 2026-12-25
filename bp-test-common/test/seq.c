#include "bp-test-common/test/seq.h"

#include "bp-test-common/test/test.h"
#include "bp-test-common/seq.h"

/*
 * Here are three dummy routines that do nothing.
 *
 * The body of a test routine doesn't matter for simple sequence equality and hashing!
 */

static bp_test_step_action_t routine_x(bp_test_context_t *ctx, const void *cookie) {
    (void)ctx;
    (void)cookie;
    return BP_TEST_STEP_ACTION_CONTINUE;
}

static bp_test_step_action_t routine_y(bp_test_context_t *ctx, const void *cookie) {
    (void)ctx;
    (void)cookie;
    return BP_TEST_STEP_ACTION_CONTINUE;
}

static unsigned int cookie_hash(const void *cookie) {
    return *(int *)cookie;
}

static bool cookie_equals(const void *cookie0, const void *cookie1) {
    return *(int *)cookie0 == *(int *)cookie1;
}

static const bp_test_cookie_impl_t COOKIE_IMPL = {
    .to_str = NULL,
    .hash = cookie_hash,
    .equals = cookie_equals
};

static const int COOKIE_R = 1;
static const int COOKIE_S = 459;
static const int COOKIE_T = 1;


// Custom Cookie Impl Steps:
//
// A == B, All other pairs aren't equal.

static const bp_test_step_t STEP_A = {
    .name = "Step A",
    .cookie = &COOKIE_R,
    .cookie_impl = &COOKIE_IMPL,
    .routine = routine_x
};

static const bp_test_step_t STEP_B = {
    .name = "Step B",
    .cookie = &COOKIE_T,
    .cookie_impl = &COOKIE_IMPL, 
    .routine = routine_x
};

static const bp_test_step_t STEP_C = {
    .name = "Step C",
    .cookie = &COOKIE_S,
    .cookie_impl = &COOKIE_IMPL, 
    .routine = routine_x
};

static const bp_test_step_t STEP_D = {
    .name = "Step D",
    .cookie = &COOKIE_R,
    .cookie_impl = &COOKIE_IMPL,
    .routine = routine_y
};

// Default Cookie Impl Steps:
//
// E == F, all other pairs are unequal.

static const bp_test_step_t STEP_E = {
    .name = "Step E",
    .cookie = &COOKIE_R,
    .cookie_impl = NULL,
    .routine = routine_y
};

static const bp_test_step_t STEP_F = {
    .name = "Step F",
    .cookie = &COOKIE_R,
    .cookie_impl = NULL, 
    .routine = routine_y
};

static const bp_test_step_t STEP_G = {
    .name = "Step G",
    // By the default cookie implementation, COOKIE_R and COOKIE_T are unequal!
    .cookie = &COOKIE_T, 
    .cookie_impl = NULL, 
    .routine = routine_y
};

static bool test_test_step_equals_and_hash(void) {
    const bp_test_step_t * const pairs[][2] = {
        {&STEP_A, &STEP_A},
        {&STEP_A, &STEP_B},
        {&STEP_E, &STEP_F},
    };

    const size_t num_pairs = sizeof(pairs) / sizeof(pairs[0]);

    for (size_t i = 0; i < num_pairs; i++) {
        const bp_test_step_t *step0 = pairs[i][0];
        const bp_test_step_t *step1 = pairs[i][1];

        TEST_EXPECT_EQ_UINT(bp_test_step_hash(step0), bp_test_step_hash(step1));

        TEST_ASSERT_TRUE(bp_test_step_equals(step0, step1));
        TEST_ASSERT_TRUE(bp_test_step_equals(step1, step0));
    }

    TEST_SUCCEED();
}

static bool test_test_step_not_equals(void) {
    const bp_test_step_t * const pairs[][2] = {
        {&STEP_A, &STEP_C},
        {&STEP_B, &STEP_C},
        {&STEP_C, &STEP_D},
        {&STEP_E, &STEP_G},
        {&STEP_F, &STEP_G},
    };
    const size_t num_pairs = sizeof(pairs) / sizeof(pairs[0]);

    for (size_t i = 0; i < num_pairs; i++) {
        const bp_test_step_t *step0 = pairs[i][0];
        const bp_test_step_t *step1 = pairs[i][1];

        TEST_ASSERT_FALSE(bp_test_step_equals(step0, step1));
        TEST_ASSERT_FALSE(bp_test_step_equals(step1, step0));
    }

    TEST_SUCCEED();
}

// A == B, E == F All other pairs unequal.

static const bp_test_step_t * const SEQ_A_STEPS[] = {
    &STEP_A,
    &STEP_B,
    &STEP_C,
    NULL
};

static const bp_test_seq_t SEQ_A = {
    .name = "Seq A",
    .steps = SEQ_A_STEPS
};

static const bp_test_step_t * const SEQ_B_STEPS[] = {
    &STEP_B,
    &STEP_A,
    &STEP_C,
    NULL
};

static const bp_test_seq_t SEQ_B = {
    .name = "Seq B",
    .steps = SEQ_B_STEPS
};

static const bp_test_step_t * const SEQ_C_STEPS[] = {
    &STEP_A,
    &STEP_B,
    &STEP_C,
    &STEP_D,
    NULL
};

static const bp_test_seq_t SEQ_C = {
    .name = "Seq C",
    .steps = SEQ_C_STEPS
};

static const bp_test_step_t * const SEQ_D_STEPS[] = {
    &STEP_A,
    &STEP_B,
    NULL
};

static const bp_test_seq_t SEQ_D = {
    .name = "Seq D",
    .steps = SEQ_D_STEPS
};

// Remember that empty sequences are allowed!

static const bp_test_step_t * const SEQ_E_STEPS[] = {
    NULL
};

static const bp_test_seq_t SEQ_E = {
    .name = "Seq E",
    .steps = SEQ_E_STEPS
};

static const bp_test_seq_t SEQ_F = {
    .name = "Seq F",
    .steps = BP_TEST_NO_STEPS
};

static bool test_test_seq_equals_and_hash(void) {
    const bp_test_seq_t * const pairs[][2] = {
        {&SEQ_A, &SEQ_A},
        {&SEQ_A, &SEQ_B},
        {&SEQ_E, &SEQ_F}
    };
    const size_t num_pairs = sizeof(pairs) / sizeof(pairs[0]);

    for (size_t i = 0; i < num_pairs; i++) {
        const bp_test_seq_t *seq0 = pairs[i][0];
        const bp_test_seq_t *seq1 = pairs[i][1];

        TEST_ASSERT_TRUE(bp_test_seq_equals(seq0, seq1));
        TEST_ASSERT_TRUE(bp_test_seq_equals(seq1, seq0));

        TEST_EXPECT_EQ_UINT(bp_test_seq_hash(seq0), bp_test_seq_hash(seq1));
    }

    TEST_SUCCEED();
}

static bool test_test_seq_not_equals(void) {
    const bp_test_seq_t * const pairs[][2] = {
        {&SEQ_A, &SEQ_C},
        {&SEQ_B, &SEQ_C},
        {&SEQ_C, &SEQ_D},
        {&SEQ_B, &SEQ_E},
        {&SEQ_C, &SEQ_F},
    };
    const size_t num_pairs = sizeof(pairs) / sizeof(pairs[0]);

    for (size_t i = 0; i < num_pairs; i++) {
        const bp_test_seq_t *seq0 = pairs[i][0];
        const bp_test_seq_t *seq1 = pairs[i][1];

        TEST_ASSERT_FALSE(bp_test_seq_equals(seq0, seq1));
        TEST_ASSERT_FALSE(bp_test_seq_equals(seq1, seq0));
    }
    TEST_SUCCEED();
}

static bool test_test_pos(void) {
    const bp_test_seq_t * const seqs[] = {
        &SEQ_A,
        &SEQ_B,
        &SEQ_C,
        &SEQ_D,
        &SEQ_E,
        &SEQ_F
    };
    const size_t num_seqs = sizeof(seqs) / sizeof(seqs[0]); 

    for (size_t i = 0; i < num_seqs; i++) {
        const bp_test_seq_t * const seq = seqs[i]; 

        bp_test_pos_t pos = {
            .seq = seq,   
            .step = seq->steps[0],
            .step_index = 0
        };

        while (pos.step) {
            size_t curr_index = pos.step_index;
            bool exp_has_next = seq->steps[curr_index + 1] != NULL;
            TEST_EXPECT_EQ_INT(exp_has_next, bp_test_pos_has_next(&pos));

            // Now actually do the mutative advancement!
            TEST_EXPECT_EQ_INT(exp_has_next, bp_test_pos_next(&pos));
            TEST_EXPECT_EQ_PTR(seq, pos.seq);

            if (exp_has_next) {
                TEST_EXPECT_EQ_PTR(seq->steps[curr_index + 1], pos.step);
                TEST_EXPECT_EQ_SIZE(curr_index + 1, pos.step_index);
            } else {
                TEST_EXPECT_EQ_PTR(NULL, pos.step);
            }
        }

        // Advancing when the position is already NULL shouldn't cause any catastrophic errors!

        TEST_ASSERT_FALSE(bp_test_pos_has_next(&pos));
        TEST_ASSERT_FALSE(bp_test_pos_next(&pos));
        TEST_EXPECT_EQ_PTR(seq, pos.seq);
        TEST_EXPECT_EQ_PTR(NULL, pos.step);
    }

    TEST_SUCCEED();
}

bool suite_seq(void) {
    enter_suite("BP Test Common Sequence");
    RUN_TEST(test_test_step_equals_and_hash);
    RUN_TEST(test_test_step_not_equals);
    RUN_TEST(test_test_seq_equals_and_hash);
    RUN_TEST(test_test_seq_not_equals);
    RUN_TEST(test_test_pos);
    return exit_suite();
}
