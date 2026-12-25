#ifndef CORE_DS_UNION_FIND_H
#define CORE_DS_UNION_FIND_H

#include <stdbool.h>
#include <stddef.h>

/*
 * Disjoint Set Union (Union-Find) with path compression + union by rank.
 * Theory: theory/03_heaps_and_trees.md
 */
typedef struct {
    size_t *parent;
    unsigned char *rank;
    size_t n;
    size_t components;
} UnionFind;

bool    uf_init(UnionFind *uf, size_t n);
void    uf_free(UnionFind *uf);
size_t  uf_find(UnionFind *uf, size_t x);
bool    uf_union(UnionFind *uf, size_t a, size_t b); /* returns true if merged */
bool    uf_connected(UnionFind *uf, size_t a, size_t b);
size_t  uf_components(const UnionFind *uf);

#endif /* CORE_DS_UNION_FIND_H */
