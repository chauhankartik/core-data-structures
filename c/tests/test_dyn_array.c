#include "dyn_array.h"
#include "test_harness.h"

static void test_push_pop_and_resize(void) {
    DynArray arr;
    ASSERT_TRUE(da_init(&arr, 2));
    ASSERT_TRUE(da_is_empty(&arr));

    for (int64_t i = 0; i < 100; i++) {
        ASSERT_TRUE(da_push_back(&arr, i * 10));
    }
    ASSERT_EQ_SIZE(100, da_size(&arr));
    ASSERT_TRUE(da_capacity(&arr) >= 100);

    int64_t v = 0;
    ASSERT_TRUE(da_get(&arr, 0, &v));
    ASSERT_EQ_INT(0, v);
    ASSERT_TRUE(da_get(&arr, 50, &v));
    ASSERT_EQ_INT(500, v);
    ASSERT_FALSE(da_get(&arr, 100, &v));

    ASSERT_TRUE(da_set(&arr, 50, 999));
    ASSERT_TRUE(da_get(&arr, 50, &v));
    ASSERT_EQ_INT(999, v);

    for (int64_t i = 99; i >= 0; i--) {
        ASSERT_TRUE(da_pop_back(&arr, &v));
        ASSERT_EQ_INT(i == 50 ? 999 : i * 10, v);
    }
    ASSERT_TRUE(da_is_empty(&arr));
    ASSERT_FALSE(da_pop_back(&arr, &v));
    da_free(&arr);
}

static void test_insert_remove_clear(void) {
    DynArray arr;
    ASSERT_TRUE(da_init(&arr, 4));
    ASSERT_TRUE(da_push_back(&arr, 10));
    ASSERT_TRUE(da_push_back(&arr, 30));
    ASSERT_TRUE(da_insert(&arr, 1, 20));
    ASSERT_TRUE(da_insert(&arr, 0, 5));
    ASSERT_TRUE(da_insert(&arr, 4, 40));
    ASSERT_FALSE(da_insert(&arr, 6, 99));

    int64_t expected[] = {5, 10, 20, 30, 40};
    for (size_t i = 0; i < 5; i++) {
        int64_t v = 0;
        ASSERT_TRUE(da_get(&arr, i, &v));
        ASSERT_EQ_INT(expected[i], v);
    }

    int64_t removed = 0;
    ASSERT_TRUE(da_remove_at(&arr, 2, &removed));
    ASSERT_EQ_INT(20, removed);
    ASSERT_EQ_SIZE(4, da_size(&arr));

    da_clear(&arr);
    ASSERT_EQ_SIZE(0, da_size(&arr));
    da_free(&arr);
}

static void test_shrink_hysteresis(void) {
    DynArray arr;
    ASSERT_TRUE(da_init(&arr, 8));
    for (int64_t i = 0; i < 64; i++) {
        ASSERT_TRUE(da_push_back(&arr, i));
    }
    size_t peak_cap = da_capacity(&arr);
    int64_t v = 0;
    for (int i = 0; i < 56; i++) {
        ASSERT_TRUE(da_pop_back(&arr, &v));
    }
    ASSERT_TRUE(da_capacity(&arr) < peak_cap);
    ASSERT_TRUE(da_capacity(&arr) >= 8);
    da_free(&arr);
}

int main(void) {
    RUN_TEST(test_push_pop_and_resize);
    RUN_TEST(test_insert_remove_clear);
    RUN_TEST(test_shrink_hysteresis);
    TEST_SUMMARY();
}
