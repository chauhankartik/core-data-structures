#ifndef CORE_DS_AVL_TREE_H
#define CORE_DS_AVL_TREE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Self-balancing AVL Tree (int64_t key -> int64_t value).
 * Theory: theory/03_heaps_and_trees.md
 *
 * Invariant: for every node, |height(left) - height(right)| <= 1.
 */
typedef struct AvlNode {
    int64_t key;
    int64_t value;
    int height;
    struct AvlNode *left;
    struct AvlNode *right;
} AvlNode;

typedef struct {
    AvlNode *root;
    size_t size;
} AvlTree;

void    avl_init(AvlTree *tree);
void    avl_free(AvlTree *tree);
size_t  avl_size(const AvlTree *tree);
int     avl_height(const AvlTree *tree); /* 0 for empty, 1 for single node */
bool    avl_insert(AvlTree *tree, int64_t key, int64_t value);
bool    avl_get(const AvlTree *tree, int64_t key, int64_t *out);
bool    avl_remove(AvlTree *tree, int64_t key);
bool    avl_is_balanced(const AvlTree *tree); /* checks AVL + BST invariants */
size_t  avl_inorder(const AvlTree *tree, int64_t *out_keys, size_t max_out);

#endif /* CORE_DS_AVL_TREE_H */
