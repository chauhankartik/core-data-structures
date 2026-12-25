package com.coreds.systems;

/**
 * Iterative bottom-up Segment Tree (2 * n primitive {@code long[]}) for point set
 * and half-open range [left, right) sum queries.
 * Theory: theory/05_systems_structures.md
 */
public class SegmentTree {
    public SegmentTree(long[] values) {
        if (values == null) {
            throw new IllegalArgumentException("values must not be null");
        }
        // TODO: build 2*n iterative segment tree
    }

    public void set(int index, long value) {
        throw new UnsupportedOperationException("TODO: implement SegmentTree.set");
    }

    /** Sum over half-open range [left, right). */
    public long querySum(int left, int right) {
        throw new UnsupportedOperationException("TODO: implement SegmentTree.querySum");
    }
}
