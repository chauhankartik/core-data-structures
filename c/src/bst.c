#include "bst.h"

#include <stdlib.h>

/* TODO: Implement unbalanced BST (see theory/03_heaps_and_trees.md)
 * - Handle all 3 deletion cases: leaf, 1 child, 2 children (inorder successor).
 * - Avoid double-decrementing size when recursively deleting the successor!
 */

void bst_init(Bst *tree) {
    if (!tree) return;
    tree->root = NULL;
    tree->size = 0;
}

void bst_free(Bst *tree) {
    (void)tree;
}

size_t bst_size(const Bst *tree) {
    return tree ? tree->size : 0;
}

bool bst_insert(Bst *tree, int64_t key, int64_t value) {
    (void)tree;
    (void)key;
    (void)value;
    return false;
}

bool bst_get(const Bst *tree, int64_t key, int64_t *out) {
    (void)tree;
    (void)key;
    (void)out;
    return false;
}

bool bst_remove(Bst *tree, int64_t key) {
    (void)tree;
    (void)key;
    return false;
}

bool bst_min(const Bst *tree, int64_t *out_key, int64_t *out_value) {
    (void)tree;
    (void)out_key;
    (void)out_value;
    return false;
}

bool bst_max(const Bst *tree, int64_t *out_key, int64_t *out_value) {
    (void)tree;
    (void)out_key;
    (void)out_value;
    return false;
}

size_t bst_height(const Bst *tree) {
    (void)tree;
    return 0;
}

size_t bst_inorder(const Bst *tree, int64_t *out_keys, size_t max_out) {
    (void)tree;
    (void)out_keys;
    (void)max_out;
    return 0;
}
