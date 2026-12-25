#ifndef CORE_DS_DYN_ARRAY_H
#define CORE_DS_DYN_ARRAY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Dynamic Array (contiguous growable array of int64_t).
 * Theory: theory/01_linear_structures.md
 *
 * Invariants:
 *   - 0 <= size <= capacity
 *   - capacity > 0 implies data != NULL
 *   - Grow by 2x when full; shrink by 2x only when size <= capacity / 4
 *     (down to a minimum capacity floor, e.g. 8).
 */
typedef struct {
    int64_t *data;
    size_t size;
    size_t capacity;
} DynArray;

bool    da_init(DynArray *arr, size_t initial_cap);
void    da_free(DynArray *arr);
size_t  da_size(const DynArray *arr);
size_t  da_capacity(const DynArray *arr);
bool    da_is_empty(const DynArray *arr);

bool    da_push_back(DynArray *arr, int64_t value);
bool    da_pop_back(DynArray *arr, int64_t *out);
bool    da_get(const DynArray *arr, size_t index, int64_t *out);
bool    da_set(DynArray *arr, size_t index, int64_t value);
bool    da_insert(DynArray *arr, size_t index, int64_t value);
bool    da_remove_at(DynArray *arr, size_t index, int64_t *out);
bool    da_reserve(DynArray *arr, size_t new_cap);
void    da_clear(DynArray *arr);

#endif /* CORE_DS_DYN_ARRAY_H */
