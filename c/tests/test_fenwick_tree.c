#include "fenwick_tree.h"
#include "test_harness.h"

static void test_fenwick_prefix_and_range(void) {
    int64_t vals[] = {3, 2, -1, 6, 5, 4, -3, 3};
    size_t n = sizeof(vals) / sizeof(vals[0]);
    FenwickTree ft;
    ASSERT_TRUE(ft_build_from(&ft, vals, n));

    int64_t s = 0;
    ASSERT_TRUE(ft_prefix_sum(&ft, 0, &s));
    ASSERT_EQ_INT(0, s);
    ASSERT_TRUE(ft_prefix_sum(&ft, 4, &s));
    ASSERT_EQ_INT(10, s);
    ASSERT_TRUE(ft_range_sum(&ft, 2, 6, &s)); /* -1 + 6 + 5 + 4 */
    ASSERT_EQ_INT(14, s);

    ASSERT_TRUE(ft_add(&ft, 3, 4)); /* index 3: 6 -> 10 */
    ASSERT_TRUE(ft_range_sum(&ft, 2, 6, &s));
    ASSERT_EQ_INT(18, s);
    ASSERT_FALSE(ft_add(&ft, 8, 1));
    ASSERT_FALSE(ft_range_sum(&ft, 5, 3, &s));

    ft_free(&ft);
}

int main(void) {
    RUN_TEST(test_fenwick_prefix_and_range);
    TEST_SUMMARY();
}
