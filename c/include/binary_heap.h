#ifndef CORE_DS_BINARY_HEAP_H
#define CORE_DS_BINARY_HEAP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Array-backed Binary Min-Heap of int64_t (0-based indexing).
 * Theory: theory/03_heaps_and_trees.md
 *
 * Invariant: data[(i - 1) / 2] <= data[i] for all 0 < i < size.
 */
typedef struct {
    int64_t *data;
    size_t size;
    size_t capacity;
} BinaryHeap;

bool    heap_init(BinaryHeap *h, size_t initial_cap);
bool    heap_build_from(BinaryHeap *h, const int64_t *values, size_t count); /* Floyd O(n) */
void    heap_free(BinaryHeap *h);
size_t  heap_size(const BinaryHeap *h);
bool    heap_is_empty(const BinaryHeap *h);
bool    heap_push(BinaryHeap *h, int64_t value);
bool    heap_pop(BinaryHeap *h, int64_t *out);
bool    heap_peek(const BinaryHeap *h, int64_t *out);

#endif /* CORE_DS_BINARY_HEAP_H */
