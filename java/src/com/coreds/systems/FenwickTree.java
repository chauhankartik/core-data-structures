package com.coreds.systems;

/**
 * Fenwick Tree / Binary Indexed Tree (0-based public API, 1-based internal {@code long[]}).
 * Theory: theory/05_systems_structures.md
 */
public class FenwickTree {
    public FenwickTree(int n) {
        if (n < 0) {
            throw new IllegalArgumentException("n must be >= 0");
        }
        // TODO: initialize tree array of length n + 1
    }

    public static FenwickTree fromArray(long[] values) {
        throw new UnsupportedOperationException("TODO: implement FenwickTree.fromArray");
    }

    public void add(int index, long delta) {
        throw new UnsupportedOperationException("TODO: implement FenwickTree.add");
    }

    /** Prefix sum over half-open range [0, endExclusive). */
    public long prefixSum(int endExclusive) {
        throw new UnsupportedOperationException("TODO: implement FenwickTree.prefixSum");
    }

    /** Range sum over half-open range [left, right). */
    public long rangeSum(int left, int right) {
        throw new UnsupportedOperationException("TODO: implement FenwickTree.rangeSum");
    }
}
