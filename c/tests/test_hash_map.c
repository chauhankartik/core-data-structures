#include "hash_map.h"
#include "test_harness.h"

static void test_put_get_update_remove(void) {
    HashMap map;
    ASSERT_TRUE(hm_init(&map, 8));

    ASSERT_TRUE(hm_put(&map, "alpha", 1));
    ASSERT_TRUE(hm_put(&map, "beta", 2));
    ASSERT_TRUE(hm_put(&map, "gamma", 3));
    ASSERT_EQ_SIZE(3, hm_size(&map));

    int64_t v = 0;
    ASSERT_TRUE(hm_get(&map, "beta", &v));
    ASSERT_EQ_INT(2, v);

    ASSERT_TRUE(hm_put(&map, "beta", 200));
    ASSERT_EQ_SIZE(3, hm_size(&map));
    ASSERT_TRUE(hm_get(&map, "beta", &v));
    ASSERT_EQ_INT(200, v);

    ASSERT_TRUE(hm_remove(&map, "alpha", &v));
    ASSERT_EQ_INT(1, v);
    ASSERT_FALSE(hm_contains(&map, "alpha"));
    ASSERT_FALSE(hm_remove(&map, "alpha", &v));
    ASSERT_EQ_SIZE(2, hm_size(&map));

    /* Re-insert across tombstone must not duplicate */
    ASSERT_TRUE(hm_put(&map, "gamma", 300));
    ASSERT_EQ_SIZE(2, hm_size(&map));
    ASSERT_TRUE(hm_get(&map, "gamma", &v));
    ASSERT_EQ_INT(300, v);

    hm_free(&map);
}

static void test_resize_and_tombstone_churn(void) {
    HashMap map;
    ASSERT_TRUE(hm_init(&map, 8));
    char key[32];

    for (int i = 0; i < 500; i++) {
        snprintf(key, sizeof(key), "key_%d", i);
        ASSERT_TRUE(hm_put(&map, key, i * 3));
    }
    ASSERT_EQ_SIZE(500, hm_size(&map));

    for (int i = 0; i < 500; i += 2) {
        snprintf(key, sizeof(key), "key_%d", i);
        int64_t out = 0;
        ASSERT_TRUE(hm_remove(&map, key, &out));
        ASSERT_EQ_INT(i * 3, out);
    }
    ASSERT_EQ_SIZE(250, hm_size(&map));

    for (int i = 1; i < 500; i += 2) {
        snprintf(key, sizeof(key), "key_%d", i);
        int64_t out = 0;
        ASSERT_TRUE(hm_get(&map, key, &out));
        ASSERT_EQ_INT(i * 3, out);
    }
    hm_free(&map);
}

int main(void) {
    RUN_TEST(test_put_get_update_remove);
    RUN_TEST(test_resize_and_tombstone_churn);
    TEST_SUMMARY();
}
