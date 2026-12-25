#include "trie.h"

#include <stdlib.h>

/* TODO: Implement Trie for lowercase ASCII ['a'..'z'] (see theory/03_heaps_and_trees.md)
 * - Reject NULL pointers or non-lowercase characters gracefully (return false).
 * - On trie_remove, prune nodes ONLY when !is_end and node has no remaining children.
 */

bool trie_init(Trie *trie) {
    (void)trie;
    return false;
}

void trie_free(Trie *trie) {
    (void)trie;
}

size_t trie_size(const Trie *trie) {
    return trie ? trie->size : 0;
}

bool trie_insert(Trie *trie, const char *word) {
    (void)trie;
    (void)word;
    return false;
}

bool trie_contains(const Trie *trie, const char *word) {
    (void)trie;
    (void)word;
    return false;
}

bool trie_starts_with(const Trie *trie, const char *prefix) {
    (void)trie;
    (void)prefix;
    return false;
}

bool trie_remove(Trie *trie, const char *word) {
    (void)trie;
    (void)word;
    return false;
}
