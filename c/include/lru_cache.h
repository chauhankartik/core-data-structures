#ifndef CORE_DS_LRU_CACHE_H
#define CORE_DS_LRU_CACHE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * O(1) LRU Cache (const char* -> int64_t).
 * Composition: Hash map (key -> node pointer) + Doubly linked list with sentinels.
 * Theory: theory/05_systems_structures.md
 */
typedef struct LruNode {
    char *key;
    int64_t value;
    struct LruNode *prev;
    struct LruNode *next;
} LruNode;

typedef struct {
    size_t capacity;
    size_t size;
    LruNode head; /* sentinel: head.next is MRU */
    LruNode tail; /* sentinel: tail.prev is LRU */
    void *index;  /* internal hash table mapping key -> LruNode* */
} LruCache;

bool    lru_init(LruCache *cache, size_t capacity);
void    lru_free(LruCache *cache);
size_t  lru_size(const LruCache *cache);
bool    lru_get(LruCache *cache, const char *key, int64_t *out);
bool    lru_put(LruCache *cache, const char *key, int64_t value);

#endif /* CORE_DS_LRU_CACHE_H */
