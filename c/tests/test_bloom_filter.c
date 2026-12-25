#include "bloom_filter.h"
#include "test_harness.h"

static void test_zero_false_negatives_and_fp_rate(void) {
    BloomFilter bf;
    ASSERT_TRUE(bf_init(&bf, 1000, 0.01));

    char buf[32];
    for (int i = 0; i < 1000; i++) {
        int len = snprintf(buf, sizeof(buf), "item_%d", i);
        bf_add(&bf, buf, (size_t)len);
    }

    /* Zero false negatives allowed */
    for (int i = 0; i < 1000; i++) {
        int len = snprintf(buf, sizeof(buf), "item_%d", i);
        ASSERT_TRUE(bf_might_contain(&bf, buf, (size_t)len));
    }

    /* False positive rate on unseen items should be reasonably close to 1% */
    int fps = 0;
    for (int i = 0; i < 1000; i++) {
        int len = snprintf(buf, sizeof(buf), "other_%d", i);
        if (bf_might_contain(&bf, buf, (size_t)len)) fps++;
    }
    ASSERT_TRUE(fps < 50); /* generous bound (< 5%) for target 1% */

    bf_clear(&bf);
    ASSERT_FALSE(bf_might_contain(&bf, "item_0", 6));
    bf_free(&bf);
}

int main(void) {
    RUN_TEST(test_zero_false_negatives_and_fp_rate);
    TEST_SUMMARY();
}
