#ifndef CORE_DS_TRIE_H
#define CORE_DS_TRIE_H

#include <stdbool.h>
#include <stddef.h>

/*
 * Trie (Prefix Tree) for lowercase ASCII strings ['a'..'z'].
 * Theory: theory/03_heaps_and_trees.md
 */
#define TRIE_ALPHA 26

typedef struct TrieNode {
    struct TrieNode *children[TRIE_ALPHA];
    bool is_end;
} TrieNode;

typedef struct {
    TrieNode *root;
    size_t size; /* number of distinct words */
} Trie;

bool    trie_init(Trie *trie);
void    trie_free(Trie *trie);
size_t  trie_size(const Trie *trie);
bool    trie_insert(Trie *trie, const char *word);
bool    trie_contains(const Trie *trie, const char *word);
bool    trie_starts_with(const Trie *trie, const char *prefix);
bool    trie_remove(Trie *trie, const char *word);

#endif /* CORE_DS_TRIE_H */
