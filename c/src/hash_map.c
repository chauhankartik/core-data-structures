#include "hash_map.h"

#include <stdlib.h>
#include <string.h>

/* TODO: Implement Open-Addressing HashMap (see theory/02_hashing.md)
 * - Hash keys using 64-bit FNV-1a.
 * - Keep capacity a power of two so index = hash & (capacity - 1).
 * - Own heap-allocated copies of keys (free on remove and hm_free).
 * - Remember first tombstone during hm_put probe, but keep probing until SLOT_EMPTY
 *   to avoid inserting duplicate keys.
 * - Rehash when (size + tombstones) / capacity > 0.70.
 */

bool hm_init(HashMap *map, size_t initial_cap) {
    (void)map;
    (void)initial_cap;
    return false;
}

void hm_free(HashMap *map) {
    (void)map;
}

size_t hm_size(const HashMap *map) {
    return map ? map->size : 0;
}

size_t hm_capacity(const HashMap *map) {
    return map ? map->capacity : 0;
}

bool hm_put(HashMap *map, const char *key, int64_t value) {
    (void)map;
    (void)key;
    (void)value;
    return false;
}

bool hm_get(const HashMap *map, const char *key, int64_t *out) {
    (void)map;
    (void)key;
    (void)out;
    return false;
}

bool hm_contains(const HashMap *map, const char *key) {
    int64_t dummy = 0;
    return hm_get(map, key, &dummy);
}

bool hm_remove(HashMap *map, const char *key, int64_t *out) {
    (void)map;
    (void)key;
    (void)out;
    return false;
}
