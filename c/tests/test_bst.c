#include "bst.h"
#include "test_harness.h"

static void test_insert_get_min_max_inorder(void) {
    Bst tree;
    bst_init(&tree);

    int64_t keys[] = {50, 30, 70, 20, 40, 60, 80};
    for (size_t i = 0; i < 7; i++) {
        ASSERT_TRUE(bst_insert(&tree, keys[i], keys[i] * 10));
    }
    ASSERT_EQ_SIZE(7, bst_size(&tree));
    ASSERT_EQ_SIZE(3, bst_height(&tree));

    /* Update existing key */
    ASSERT_TRUE(bst_insert(&tree, 40, 4040));
    ASSERT_EQ_SIZE(7, bst_size(&tree));
    int64_t v = 0;
    ASSERT_TRUE(bst_get(&tree, 40, &v));
    ASSERT_EQ_INT(4040, v);

    int64_t mk = 0, mv = 0;
    ASSERT_TRUE(bst_min(&tree, &mk, &mv));
    ASSERT_EQ_INT(20, mk);
    ASSERT_TRUE(bst_max(&tree, &mk, &mv));
    ASSERT_EQ_INT(80, mk);

    int64_t out[7];
    ASSERT_EQ_SIZE(7, bst_inorder(&tree, out, 7));
    int64_t expected[] = {20, 30, 40, 50, 60, 70, 80};
    for (size_t i = 0; i < 7; i++) {
        ASSERT_EQ_INT(expected[i], out[i]);
    }
    bst_free(&tree);
}

static void test_delete_all_cases(void) {
    Bst tree;
    bst_init(&tree);
    int64_t keys[] = {50, 30, 70, 20, 40, 60, 80, 65};
    for (size_t i = 0; i < 8; i++) {
        ASSERT_TRUE(bst_insert(&tree, keys[i], i));
    }

    ASSERT_TRUE(bst_remove(&tree, 20)); /* leaf */
    ASSERT_TRUE(bst_remove(&tree, 60)); /* 1 child (65) */
    ASSERT_TRUE(bst_remove(&tree, 50)); /* 2 children (root) */
    ASSERT_FALSE(bst_remove(&tree, 999));
    ASSERT_EQ_SIZE(5, bst_size(&tree));

    int64_t out[5];
    ASSERT_EQ_SIZE(5, bst_inorder(&tree, out, 5));
    int64_t expected[] = {30, 40, 65, 70, 80};
    for (size_t i = 0; i < 5; i++) {
        ASSERT_EQ_INT(expected[i], out[i]);
    }
    bst_free(&tree);
}

int main(void) {
    RUN_TEST(test_insert_get_min_max_inorder);
    RUN_TEST(test_delete_all_cases);
    TEST_SUMMARY();
}
