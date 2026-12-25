#include "binary_heap.h"

#include <stdlib.h>

/* TODO: Implement Binary Min-Heap (see theory/03_heaps_and_trees.md)
 * - 0-based: parent = (i - 1) / 2, left = 2 * i + 1, right = 2 * i + 2.
 * - Use Floyd's O(n) bottom-up sift_down in heap_build_from.
 */

bool heap_init(BinaryHeap *h, size_t initial_cap) {
    (void)h;
    (void)initial_cap;
    return false;
}

bool heap_build_from(BinaryHeap *h, const int64_t *values, size_t count) {
    (void)h;
    (void)values;
    (void)count;
    return false;
}

void heap_free(BinaryHeap *h) {
    (void)h;
}

size_t heap_size(const BinaryHeap *h) {
    return h ? h->size : 0;
}

bool heap_is_empty(const BinaryHeap *h) {
    return heap_size(h) == 0;
}

bool heap_push(BinaryHeap *h, int64_t value) {
    (void)h;
    (void)value;
    return false;
}

bool heap_pop(BinaryHeap *h, int64_t *out) {
    (void)h;
    (void)out;
    return false;
}

bool heap_peek(const BinaryHeap *h, int64_t *out) {
    (void)h;
    (void)out;
    return false;
}
