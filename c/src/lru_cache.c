#include "lru_cache.h"
#include "hash_map.h"

#include <stdlib.h>
#include <string.h>

/* TODO: Implement O(1) LRU Cache (see theory/05_systems_structures.md)
 * - Initialize sentinel links: head.next = &tail; tail.prev = &head.
 * - Note: hash_map.h stores int64_t values — you can store (int64_t)(uintptr_t)node
 *   OR write a dedicated internal pointer hash table inside this file.
 * - On eviction, unlink tail.prev, remove its key from the index, and free/reuse node.
 * - On lru_free, free all nodes (and their owned key copies) plus the index.
 */

bool lru_init(LruCache *cache, size_t capacity) {
    (void)cache;
    (void)capacity;
    return false;
}

void lru_free(LruCache *cache) {
    (void)cache;
}

size_t lru_size(const LruCache *cache) {
    return cache ? cache->size : 0;
}

bool lru_get(LruCache *cache, const char *key, int64_t *out) {
    (void)cache;
    (void)key;
    (void)out;
    return false;
}

bool lru_put(LruCache *cache, const char *key, int64_t value) {
    (void)cache;
    (void)key;
    (void)value;
    return false;
}
