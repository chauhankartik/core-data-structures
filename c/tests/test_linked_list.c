#include "linked_list.h"
#include "test_harness.h"

static void test_singly_basic_and_reverse(void) {
    SinglyList list;
    slist_init(&list);

    int64_t v = 0;
    ASSERT_FALSE(slist_pop_front(&list, &v));
    ASSERT_FALSE(slist_pop_back(&list, &v));

    ASSERT_TRUE(slist_push_back(&list, 2));
    ASSERT_TRUE(slist_push_front(&list, 1));
    ASSERT_TRUE(slist_push_back(&list, 3));
    ASSERT_TRUE(slist_push_back(&list, 4));
    ASSERT_EQ_SIZE(4, slist_size(&list));

    slist_reverse(&list);
    int64_t expected[] = {4, 3, 2, 1};
    for (size_t i = 0; i < 4; i++) {
        ASSERT_TRUE(slist_get(&list, i, &v));
        ASSERT_EQ_INT(expected[i], v);
    }

    ASSERT_TRUE(slist_remove_value(&list, 3));
    ASSERT_FALSE(slist_remove_value(&list, 99));
    ASSERT_EQ_SIZE(3, slist_size(&list));

    ASSERT_TRUE(slist_pop_back(&list, &v));
    ASSERT_EQ_INT(1, v);
    ASSERT_TRUE(slist_pop_front(&list, &v));
    ASSERT_EQ_INT(4, v);
    ASSERT_TRUE(slist_pop_back(&list, &v));
    ASSERT_EQ_INT(2, v);
    ASSERT_EQ_SIZE(0, slist_size(&list));
    slist_free(&list);
}

static void test_doubly_basic_and_unlink(void) {
    DoublyList list;
    dlist_init(&list);

    ASSERT_TRUE(dlist_push_back(&list, 10));
    ASSERT_TRUE(dlist_push_back(&list, 20));
    ASSERT_TRUE(dlist_push_back(&list, 30));
    ASSERT_TRUE(dlist_push_front(&list, 5));
    ASSERT_EQ_SIZE(4, dlist_size(&list));

    DListNode *mid = list.head->next; /* 10 */
    ASSERT_TRUE(dlist_unlink(&list, mid));
    ASSERT_EQ_SIZE(3, dlist_size(&list));

    int64_t v = 0;
    ASSERT_TRUE(dlist_get(&list, 0, &v));
    ASSERT_EQ_INT(5, v);
    ASSERT_TRUE(dlist_get(&list, 1, &v));
    ASSERT_EQ_INT(20, v);
    ASSERT_TRUE(dlist_get(&list, 2, &v));
    ASSERT_EQ_INT(30, v);

    ASSERT_TRUE(dlist_pop_back(&list, &v));
    ASSERT_EQ_INT(30, v);
    ASSERT_TRUE(dlist_pop_front(&list, &v));
    ASSERT_EQ_INT(5, v);
    ASSERT_TRUE(dlist_pop_front(&list, &v));
    ASSERT_EQ_INT(20, v);
    ASSERT_FALSE(dlist_pop_back(&list, &v));
    dlist_free(&list);
}

int main(void) {
    RUN_TEST(test_singly_basic_and_reverse);
    RUN_TEST(test_doubly_basic_and_unlink);
    TEST_SUMMARY();
}
