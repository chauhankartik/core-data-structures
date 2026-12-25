#include "stack_queue.h"
#include "test_harness.h"

static void test_stack(void) {
    IntStack s;
    ASSERT_TRUE(stack_init(&s, 2));
    int64_t v = 0;
    ASSERT_FALSE(stack_pop(&s, &v));
    ASSERT_FALSE(stack_peek(&s, &v));

    for (int64_t i = 1; i <= 50; i++) {
        ASSERT_TRUE(stack_push(&s, i));
    }
    ASSERT_EQ_SIZE(50, stack_size(&s));
    ASSERT_TRUE(stack_peek(&s, &v));
    ASSERT_EQ_INT(50, v);

    for (int64_t i = 50; i >= 1; i--) {
        ASSERT_TRUE(stack_pop(&s, &v));
        ASSERT_EQ_INT(i, v);
    }
    ASSERT_TRUE(stack_is_empty(&s));
    stack_free(&s);
}

static void test_deque_wrap_and_resize(void) {
    IntDeque dq;
    ASSERT_TRUE(deque_init(&dq, 4));

    int64_t v = 0;
    ASSERT_TRUE(deque_push_back(&dq, 1));
    ASSERT_TRUE(deque_push_back(&dq, 2));
    ASSERT_TRUE(deque_pop_front(&dq, &v));
    ASSERT_EQ_INT(1, v);
    ASSERT_TRUE(deque_push_back(&dq, 3));
    ASSERT_TRUE(deque_push_back(&dq, 4));
    ASSERT_TRUE(deque_push_back(&dq, 5)); /* wrapped! */
    ASSERT_TRUE(deque_push_front(&dq, 1)); /* triggers resize while wrapped */

    for (int64_t i = 6; i <= 20; i++) {
        ASSERT_TRUE(deque_push_back(&dq, i));
    }
    ASSERT_EQ_SIZE(20, deque_size(&dq));

    ASSERT_TRUE(deque_peek_front(&dq, &v));
    ASSERT_EQ_INT(1, v);
    ASSERT_TRUE(deque_peek_back(&dq, &v));
    ASSERT_EQ_INT(20, v);

    for (int64_t i = 1; i <= 20; i++) {
        ASSERT_TRUE(deque_pop_front(&dq, &v));
        ASSERT_EQ_INT(i, v);
    }
    ASSERT_TRUE(deque_is_empty(&dq));
    ASSERT_FALSE(deque_pop_back(&dq, &v));
    deque_free(&dq);
}

int main(void) {
    RUN_TEST(test_stack);
    RUN_TEST(test_deque_wrap_and_resize);
    TEST_SUMMARY();
}
