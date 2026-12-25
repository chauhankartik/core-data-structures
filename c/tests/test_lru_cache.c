#include "lru_cache.h"
#include "test_harness.h"

static void test_lru_eviction_order(void) {
    LruCache c;
    ASSERT_TRUE(lru_init(&c, 2));

    ASSERT_TRUE(lru_put(&c, "a", 1));
    ASSERT_TRUE(lru_put(&c, "b", 2));
    ASSERT_EQ_SIZE(2, lru_size(&c));

    int64_t v = 0;
    ASSERT_TRUE(lru_get(&c, "a", &v)); /* a becomes MRU, b becomes LRU */
    ASSERT_EQ_INT(1, v);

    ASSERT_TRUE(lru_put(&c, "c", 3)); /* evicts b */
    ASSERT_FALSE(lru_get(&c, "b", &v));
    ASSERT_TRUE(lru_get(&c, "a", &v));
    ASSERT_EQ_INT(1, v);
    ASSERT_TRUE(lru_get(&c, "c", &v));
    ASSERT_EQ_INT(3, v);

    /* Update existing key refreshes recency */
    ASSERT_TRUE(lru_put(&c, "a", 10));
    ASSERT_TRUE(lru_put(&c, "d", 4)); /* evicts c */
    ASSERT_FALSE(lru_get(&c, "c", &v));
    ASSERT_TRUE(lru_get(&c, "a", &v));
    ASSERT_EQ_INT(10, v);
    ASSERT_TRUE(lru_get(&c, "d", &v));
    ASSERT_EQ_INT(4, v);

    lru_free(&c);
}

int main(void) {
    RUN_TEST(test_lru_eviction_order);
    TEST_SUMMARY();
}
