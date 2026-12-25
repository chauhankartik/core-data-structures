#include "avl_tree.h"

#include <stdlib.h>

/* TODO: Implement self-balancing AVL Tree (see theory/03_heaps_and_trees.md)
 * - height(NULL) = 0, height(leaf) = 1.
 * - Balance factor bf = height(left) - height(right).
 * - Handle LL, LR, RR, RL rotations after insert AND remove.
 * - Update old root height BEFORE new root height inside each rotation!
 */

void avl_init(AvlTree *tree) {
    if (!tree) return;
    tree->root = NULL;
    tree->size = 0;
}

void avl_free(AvlTree *tree) {
    (void)tree;
}

size_t avl_size(const AvlTree *tree) {
    return tree ? tree->size : 0;
}

int avl_height(const AvlTree *tree) {
    if (!tree || !tree->root) return 0;
    return tree->root->height;
}

bool avl_insert(AvlTree *tree, int64_t key, int64_t value) {
    (void)tree;
    (void)key;
    (void)value;
    return false;
}

bool avl_get(const AvlTree *tree, int64_t key, int64_t *out) {
    (void)tree;
    (void)key;
    (void)out;
    return false;
}

bool avl_remove(AvlTree *tree, int64_t key) {
    (void)tree;
    (void)key;
    return false;
}

bool avl_is_balanced(const AvlTree *tree) {
    (void)tree;
    return false;
}

size_t avl_inorder(const AvlTree *tree, int64_t *out_keys, size_t max_out) {
    (void)tree;
    (void)out_keys;
    (void)max_out;
    return 0;
}
