#ifndef CORE_DS_FENWICK_TREE_H
#define CORE_DS_FENWICK_TREE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Fenwick Tree / Binary Indexed Tree (0-based public API, 1-based internal).
 * Theory: theory/05_systems_structures.md
 */
typedef struct {
    int64_t *tree; /* length n + 1 */
    size_t n;
} FenwickTree;

bool    ft_init(FenwickTree *ft, size_t n);
bool    ft_build_from(FenwickTree *ft, const int64_t *values, size_t n);
void    ft_free(FenwickTree *ft);
bool    ft_add(FenwickTree *ft, size_t index, int64_t delta);        /* 0-based index */
bool    ft_prefix_sum(const FenwickTree *ft, size_t end_excl, int64_t *out); /* [0, end_excl) */
bool    ft_range_sum(const FenwickTree *ft, size_t l, size_t r, int64_t *out); /* [l, r) */

#endif /* CORE_DS_FENWICK_TREE_H */
