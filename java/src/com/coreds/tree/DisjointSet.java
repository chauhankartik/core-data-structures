package com.coreds.tree;

/**
 * Disjoint Set Union (Union-Find) with path compression + union by rank.
 * Theory: theory/03_heaps_and_trees.md
 */
public class DisjointSet {
    public DisjointSet(int n) {
        if (n < 0) {
            throw new IllegalArgumentException("n must be >= 0");
        }
        // TODO: initialize parent and rank arrays
    }

    public int find(int x) {
        throw new UnsupportedOperationException("TODO: implement DisjointSet.find");
    }

    public boolean union(int a, int b) {
        throw new UnsupportedOperationException("TODO: implement DisjointSet.union");
    }

    public boolean connected(int a, int b) {
        throw new UnsupportedOperationException("TODO: implement DisjointSet.connected");
    }

    public int components() {
        throw new UnsupportedOperationException("TODO: implement DisjointSet.components");
    }
}
