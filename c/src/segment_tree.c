#include "segment_tree.h"

#include <stdlib.h>

/* TODO: Implement iterative bottom-up Segment Tree (see theory/05_systems_structures.md)
 * - Array size is 2 * n; leaves occupy [n .. 2*n - 1], internal nodes [1 .. n - 1].
 * - Query half-open [l, r) without recursion.
 */

bool st_init(SegmentTree *st, const int64_t *values, size_t n) {
    (void)st;
    (void)values;
    (void)n;
    return false;
}

void st_free(SegmentTree *st) {
    (void)st;
}

bool st_set(SegmentTree *st, size_t index, int64_t value) {
    (void)st;
    (void)index;
    (void)value;
    return false;
}

bool st_query_sum(const SegmentTree *st, size_t l, size_t r, int64_t *out) {
    (void)st;
    (void)l;
    (void)r;
    (void)out;
    return false;
}
