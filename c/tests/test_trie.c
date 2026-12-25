#include "trie.h"
#include "test_harness.h"

static void test_trie_insert_search_prefix_delete(void) {
    Trie t;
    ASSERT_TRUE(trie_init(&t));

    ASSERT_TRUE(trie_insert(&t, "car"));
    ASSERT_TRUE(trie_insert(&t, "card"));
    ASSERT_TRUE(trie_insert(&t, "care"));
    ASSERT_TRUE(trie_insert(&t, "cat"));
    ASSERT_TRUE(trie_insert(&t, "car")); /* duplicate */
    ASSERT_EQ_SIZE(4, trie_size(&t));

    ASSERT_TRUE(trie_contains(&t, "car"));
    ASSERT_TRUE(trie_contains(&t, "card"));
    ASSERT_FALSE(trie_contains(&t, "ca"));
    ASSERT_TRUE(trie_starts_with(&t, "ca"));
    ASSERT_FALSE(trie_starts_with(&t, "dog"));
    ASSERT_FALSE(trie_insert(&t, "Bad!")); /* reject non lowercase ASCII */

    /* Delete prefix word while keeping longer words */
    ASSERT_TRUE(trie_remove(&t, "car"));
    ASSERT_FALSE(trie_contains(&t, "car"));
    ASSERT_TRUE(trie_contains(&t, "card"));
    ASSERT_TRUE(trie_starts_with(&t, "car"));
    ASSERT_EQ_SIZE(3, trie_size(&t));

    ASSERT_TRUE(trie_remove(&t, "cat"));
    ASSERT_FALSE(trie_starts_with(&t, "cat"));
    ASSERT_FALSE(trie_remove(&t, "missing"));
    ASSERT_EQ_SIZE(2, trie_size(&t));

    trie_free(&t);
}

int main(void) {
    RUN_TEST(test_trie_insert_search_prefix_delete);
    TEST_SUMMARY();
}
