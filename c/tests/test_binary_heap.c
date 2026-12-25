#include "binary_heap.h"
#include "test_harness.h"

static void test_push_pop_sorted(void) {
    BinaryHeap h;
    ASSERT_TRUE(heap_init(&h, 2));
    int64_t nums[] = {42, -5, 17, 0, 99, -100, 17, 3};
    size_t n = sizeof(nums) / sizeof(nums[0]);

    for (size_t i = 0; i < n; i++) {
        ASSERT_TRUE(heap_push(&h, nums[i]));
    }
    ASSERT_EQ_SIZE(n, heap_size(&h));

    int64_t expected[] = {-100, -5, 0, 3, 17, 17, 42, 99};
    int64_t v = 0;
    for (size_t i = 0; i < n; i++) {
        ASSERT_TRUE(heap_peek(&h, &v));
        ASSERT_EQ_INT(expected[i], v);
        ASSERT_TRUE(heap_pop(&h, &v));
        ASSERT_EQ_INT(expected[i], v);
    }
    ASSERT_TRUE(heap_is_empty(&h));
    ASSERT_FALSE(heap_pop(&h, &v));
    heap_free(&h);
}

static void test_floyd_heapify(void) {
    int64_t nums[] = {9, 4, 7, 1, -2, 6, 5};
    size_t n = sizeof(nums) / sizeof(nums[0]);
    BinaryHeap h;
    ASSERT_TRUE(heap_build_from(&h, nums, n));
    int64_t expected[] = {-2, 1, 4, 5, 6, 7, 9};
    int64_t v = 0;
    for (size_t i = 0; i < n; i++) {
        ASSERT_TRUE(heap_pop(&h, &v));
        ASSERT_EQ_INT(expected[i], v);
    }
    heap_free(&h);
}

int main(void) {
    RUN_TEST(test_push_pop_sorted);
    RUN_TEST(test_floyd_heapify);
    TEST_SUMMARY();
}
