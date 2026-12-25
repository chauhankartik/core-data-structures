#include "union_find.h"
#include "test_harness.h"

static void test_union_find_components(void) {
    UnionFind uf;
    ASSERT_TRUE(uf_init(&uf, 6));
    ASSERT_EQ_SIZE(6, uf_components(&uf));
    ASSERT_FALSE(uf_connected(&uf, 0, 1));

    ASSERT_TRUE(uf_union(&uf, 0, 1));
    ASSERT_TRUE(uf_union(&uf, 1, 2));
    ASSERT_FALSE(uf_union(&uf, 0, 2)); /* already connected */
    ASSERT_EQ_SIZE(4, uf_components(&uf));
    ASSERT_TRUE(uf_connected(&uf, 0, 2));

    ASSERT_TRUE(uf_union(&uf, 3, 4));
    ASSERT_EQ_SIZE(3, uf_components(&uf));
    ASSERT_FALSE(uf_connected(&uf, 2, 4));

    ASSERT_TRUE(uf_union(&uf, 2, 4));
    ASSERT_EQ_SIZE(2, uf_components(&uf));
    ASSERT_TRUE(uf_connected(&uf, 0, 3));
    ASSERT_FALSE(uf_connected(&uf, 0, 5));

    uf_free(&uf);
}

int main(void) {
    RUN_TEST(test_union_find_components);
    TEST_SUMMARY();
}
