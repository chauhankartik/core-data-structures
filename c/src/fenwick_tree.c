#include "fenwick_tree.h"

#include <stdlib.h>

/* TODO: Implement Fenwick Tree / BIT (see theory/05_systems_structures.md)
 * - Public API is 0-based; internal tree array is 1-based (length n + 1).
 * - Low bit step: i += (i & (~i + 1))  or cast to ptrdiff_t for i & -i without unsigned warning.
 * - Tip: ft_build_from can run in O(n) by propagating tree[i] to parent i + lsb(i).
 */

bool ft_init(FenwickTree *ft, size_t n) {
    (void)ft;
    (void)n;
    return false;
}

bool ft_build_from(FenwickTree *ft, const int64_t *values, size_t n) {
    (void)ft;
    (void)values;
    (void)n;
    return false;
}

void ft_free(FenwickTree *ft) {
    (void)ft;
}

bool ft_add(FenwickTree *ft, size_t index, int64_t delta) {
    (void)ft;
    (void)index;
    (void)delta;
    return false;
}

bool ft_prefix_sum(const FenwickTree *ft, size_t end_excl, int64_t *out) {
    (void)ft;
    (void)end_excl;
    (void)out;
    return false;
}

bool ft_range_sum(const FenwickTree *ft, size_t l, size_t r, int64_t *out) {
    (void)ft;
    (void)l;
    (void)r;
    (void)out;
    return false;
}
