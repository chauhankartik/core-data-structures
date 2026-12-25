#include "dyn_array.h"

#include <stdlib.h>
#include <string.h>

/* TODO: Implement Dynamic Array (see theory/01_linear_structures.md)
 * - Use safe realloc pattern (save to tmp pointer first).
 * - Check overflow before computing byte count.
 * - Shrink only when size <= capacity / 4 (keep minimum floor of 8).
 */

bool da_init(DynArray *arr, size_t initial_cap) {
    (void)arr;
    (void)initial_cap;
    return false;
}

void da_free(DynArray *arr) {
    (void)arr;
}

size_t da_size(const DynArray *arr) {
    return arr ? arr->size : 0;
}

size_t da_capacity(const DynArray *arr) {
    return arr ? arr->capacity : 0;
}

bool da_is_empty(const DynArray *arr) {
    return da_size(arr) == 0;
}

bool da_push_back(DynArray *arr, int64_t value) {
    (void)arr;
    (void)value;
    return false;
}

bool da_pop_back(DynArray *arr, int64_t *out) {
    (void)arr;
    (void)out;
    return false;
}

bool da_get(const DynArray *arr, size_t index, int64_t *out) {
    (void)arr;
    (void)index;
    (void)out;
    return false;
}

bool da_set(DynArray *arr, size_t index, int64_t value) {
    (void)arr;
    (void)index;
    (void)value;
    return false;
}

bool da_insert(DynArray *arr, size_t index, int64_t value) {
    (void)arr;
    (void)index;
    (void)value;
    return false;
}

bool da_remove_at(DynArray *arr, size_t index, int64_t *out) {
    (void)arr;
    (void)index;
    (void)out;
    return false;
}

bool da_reserve(DynArray *arr, size_t new_cap) {
    (void)arr;
    (void)new_cap;
    return false;
}

void da_clear(DynArray *arr) {
    (void)arr;
}
