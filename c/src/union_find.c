#include "union_find.h"

#include <stdlib.h>

/* TODO: Implement Disjoint Set Union (see theory/03_heaps_and_trees.md)
 * - Path compression in uf_find.
 * - Union by rank in uf_union; decrement components only when two distinct sets merge.
 */

bool uf_init(UnionFind *uf, size_t n) {
    (void)uf;
    (void)n;
    return false;
}

void uf_free(UnionFind *uf) {
    (void)uf;
}

size_t uf_find(UnionFind *uf, size_t x) {
    (void)uf;
    return x;
}

bool uf_union(UnionFind *uf, size_t a, size_t b) {
    (void)uf;
    (void)a;
    (void)b;
    return false;
}

bool uf_connected(UnionFind *uf, size_t a, size_t b) {
    (void)uf;
    (void)a;
    (void)b;
    return false;
}

size_t uf_components(const UnionFind *uf) {
    return uf ? uf->components : 0;
}
