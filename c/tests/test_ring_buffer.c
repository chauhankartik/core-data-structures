#include "ring_buffer.h"
#include "test_harness.h"

static void test_ring_buffer_bounded(void) {
    RingBuffer rb;
    ASSERT_TRUE(rb_init(&rb, 4));
    ASSERT_TRUE(rb_is_empty(&rb));
    ASSERT_EQ_SIZE(4, rb_capacity(&rb));

    for (int64_t i = 1; i <= 4; i++) {
        ASSERT_TRUE(rb_push(&rb, i));
    }
    ASSERT_TRUE(rb_is_full(&rb));
    ASSERT_FALSE(rb_push(&rb, 5));

    int64_t v = 0;
    ASSERT_TRUE(rb_peek(&rb, &v));
    ASSERT_EQ_INT(1, v);
    ASSERT_TRUE(rb_pop(&rb, &v));
    ASSERT_EQ_INT(1, v);
    ASSERT_TRUE(rb_push(&rb, 5));

    for (int64_t expected = 2; expected <= 5; expected++) {
        ASSERT_TRUE(rb_pop(&rb, &v));
        ASSERT_EQ_INT(expected, v);
    }
    ASSERT_TRUE(rb_is_empty(&rb));
    rb_free(&rb);
}

static void test_ring_buffer_overwrite(void) {
    RingBuffer rb;
    ASSERT_TRUE(rb_init(&rb, 3));
    rb_push_overwrite(&rb, 1);
    rb_push_overwrite(&rb, 2);
    rb_push_overwrite(&rb, 3);
    rb_push_overwrite(&rb, 4); /* drops 1 */
    rb_push_overwrite(&rb, 5); /* drops 2 */

    ASSERT_EQ_SIZE(3, rb_size(&rb));
    int64_t v = 0;
    ASSERT_TRUE(rb_pop(&rb, &v));
    ASSERT_EQ_INT(3, v);
    ASSERT_TRUE(rb_pop(&rb, &v));
    ASSERT_EQ_INT(4, v);
    ASSERT_TRUE(rb_pop(&rb, &v));
    ASSERT_EQ_INT(5, v);
    rb_free(&rb);
}

int main(void) {
    RUN_TEST(test_ring_buffer_bounded);
    RUN_TEST(test_ring_buffer_overwrite);
    TEST_SUMMARY();
}
