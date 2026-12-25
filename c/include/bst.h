#ifndef CORE_DS_BST_H
#define CORE_DS_BST_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Unbalanced Binary Search Tree (int64_t key -> int64_t value).
 * Theory: theory/03_heaps_and_trees.md
 */
typedef struct BstNode {
    int64_t key;
    int64_t value;
    struct BstNode *left;
    struct BstNode *right;
} BstNode;

typedef struct {
    BstNode *root;
    size_t size;
} Bst;

void    bst_init(Bst *tree);
void    bst_free(Bst *tree);
size_t  bst_size(const Bst *tree);
bool    bst_insert(Bst *tree, int64_t key, int64_t value); /* updates value if key exists */
bool    bst_get(const Bst *tree, int64_t key, int64_t *out);
bool    bst_remove(Bst *tree, int64_t key);
bool    bst_min(const Bst *tree, int64_t *out_key, int64_t *out_value);
bool    bst_max(const Bst *tree, int64_t *out_key, int64_t *out_value);
size_t  bst_height(const Bst *tree); /* 0 for empty, 1 for single node */
size_t  bst_inorder(const Bst *tree, int64_t *out_keys, size_t max_out);

#endif /* CORE_DS_BST_H */
