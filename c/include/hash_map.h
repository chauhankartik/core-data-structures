#ifndef CORE_DS_HASH_MAP_H
#define CORE_DS_HASH_MAP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * String-keyed Hash Map (const char* -> int64_t) using open addressing
 * with linear probing and tombstones (owns copies of keys).
 * Theory: theory/02_hashing.md
 *
 * Invariants:
 *   - capacity is a power of two (minimum 8)
 *   - size = number of SLOT_OCCUPIED slots
 *   - tombstones = number of SLOT_TOMBSTONE slots
 *   - rehash when (size + tombstones) / capacity > 0.70
 *     (double capacity if size / capacity > 0.50; else purge tombstones in place)
 */
typedef enum {
    SLOT_EMPTY = 0,
    SLOT_OCCUPIED = 1,
    SLOT_TOMBSTONE = 2
} SlotState;

typedef struct {
    char *key;
    int64_t value;
    uint8_t state;
} HashSlot;

typedef struct {
    HashSlot *slots;
    size_t capacity;
    size_t size;
    size_t tombstones;
} HashMap;

bool    hm_init(HashMap *map, size_t initial_cap);
void    hm_free(HashMap *map);
size_t  hm_size(const HashMap *map);
size_t  hm_capacity(const HashMap *map);
bool    hm_put(HashMap *map, const char *key, int64_t value);
bool    hm_get(const HashMap *map, const char *key, int64_t *out);
bool    hm_contains(const HashMap *map, const char *key);
bool    hm_remove(HashMap *map, const char *key, int64_t *out);

#endif /* CORE_DS_HASH_MAP_H */
