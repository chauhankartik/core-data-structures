package com.coreds.tree;

import java.util.List;

/**
 * Self-balancing AVL Tree (height balance factor in {-1, 0, +1}).
 * Theory: theory/03_heaps_and_trees.md
 */
public class AvlTree<K extends Comparable<K>, V> {
    public int size() {
        throw new UnsupportedOperationException("TODO: implement AvlTree.size");
    }

    public int height() {
        throw new UnsupportedOperationException("TODO: implement AvlTree.height");
    }

    public void put(K key, V value) {
        throw new UnsupportedOperationException("TODO: implement AvlTree.put");
    }

    public V get(K key) {
        throw new UnsupportedOperationException("TODO: implement AvlTree.get");
    }

    public boolean remove(K key) {
        throw new UnsupportedOperationException("TODO: implement AvlTree.remove");
    }

    public boolean isBalanced() {
        throw new UnsupportedOperationException("TODO: implement AvlTree.isBalanced");
    }

    public List<K> inorderKeys() {
        throw new UnsupportedOperationException("TODO: implement AvlTree.inorderKeys");
    }
}
