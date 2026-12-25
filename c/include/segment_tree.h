#ifndef CORE_DS_SEGMENT_TREE_H
#define CORE_DS_SEGMENT_TREE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Iterative Bottom-Up Segment Tree (2 * n array) supporting point set
 * and half-open range [l, r) sum queries.
 * Theory: theory/05_systems_structures.md
 */
typedef struct {
    int64_t *tree; /* length 2 * n */
    size_t n;
} SegmentTree;

bool    st_init(SegmentTree *st, const int64_t *values, size_t n);
void    st_free(SegmentTree *st);
bool    st_set(SegmentTree *st, size_t index, int64_t value);
bool    st_query_sum(const SegmentTree *st, size_t l, size_t r, int64_t *out); /* [l, r) */

#endif /* CORE_DS_SEGMENT_TREE_H */
