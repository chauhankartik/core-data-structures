#include "avl_tree.h"
#include "test_harness.h"

static void test_sorted_insert_stays_balanced(void) {
    AvlTree tree;
    avl_init(&tree);

    for (int64_t i = 1; i <= 1000; i++) {
        ASSERT_TRUE(avl_insert(&tree, i, i * 2));
    }
    ASSERT_EQ_SIZE(1000, avl_size(&tree));
    ASSERT_TRUE(avl_is_balanced(&tree));
    /* Theoretical AVL max height for 1000 nodes is <= 14 */
    ASSERT_TRUE(avl_height(&tree) <= 14);

    int64_t v = 0;
    ASSERT_TRUE(avl_get(&tree, 500, &v));
    ASSERT_EQ_INT(1000, v);
    ASSERT_FALSE(avl_get(&tree, 1001, &v));
    avl_free(&tree);
}

static void test_rotations_and_deletions(void) {
    AvlTree tree;
    avl_init(&tree);

    /* Triggers LR and RL cases */
    int64_t keys[] = {30, 10, 20, 40, 35, 50, 45, 5, 15, 25};
    size_t n = sizeof(keys) / sizeof(keys[0]);
    for (size_t i = 0; i < n; i++) {
        ASSERT_TRUE(avl_insert(&tree, keys[i], keys[i]));
        ASSERT_TRUE(avl_is_balanced(&tree));
    }

    int64_t to_del[] = {20, 10, 30, 40};
    for (size_t i = 0; i < 4; i++) {
        ASSERT_TRUE(avl_remove(&tree, to_del[i]));
        ASSERT_TRUE(avl_is_balanced(&tree));
    }
    ASSERT_EQ_SIZE(6, avl_size(&tree));

    int64_t out[6];
    ASSERT_EQ_SIZE(6, avl_inorder(&tree, out, 6));
    int64_t expected[] = {5, 15, 25, 35, 45, 50};
    for (size_t i = 0; i < 6; i++) {
        ASSERT_EQ_INT(expected[i], out[i]);
    }
    avl_free(&tree);
}

int main(void) {
    RUN_TEST(test_sorted_insert_stays_balanced);
    RUN_TEST(test_rotations_and_deletions);
    TEST_SUMMARY();
}
