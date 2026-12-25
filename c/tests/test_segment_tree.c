#include "segment_tree.h"
#include "test_harness.h"

static void test_segment_tree_sum(void) {
    int64_t vals[] = {5, 8, 6, 3, 2, 7, 2, 6};
    size_t n = sizeof(vals) / sizeof(vals[0]);
    SegmentTree st;
    ASSERT_TRUE(st_init(&st, vals, n));

    int64_t s = 0;
    ASSERT_TRUE(st_query_sum(&st, 0, n, &s));
    ASSERT_EQ_INT(39, s);
    ASSERT_TRUE(st_query_sum(&st, 2, 5, &s)); /* 6 + 3 + 2 */
    ASSERT_EQ_INT(11, s);
    ASSERT_TRUE(st_query_sum(&st, 3, 3, &s));
    ASSERT_EQ_INT(0, s);

    ASSERT_TRUE(st_set(&st, 3, 10)); /* 3 -> 10 (+7) */
    ASSERT_TRUE(st_query_sum(&st, 2, 5, &s));
    ASSERT_EQ_INT(18, s);
    ASSERT_TRUE(st_query_sum(&st, 0, n, &s));
    ASSERT_EQ_INT(46, s);
    ASSERT_FALSE(st_set(&st, 8, 1));

    st_free(&st);
}

int main(void) {
    RUN_TEST(test_segment_tree_sum);
    TEST_SUMMARY();
}
