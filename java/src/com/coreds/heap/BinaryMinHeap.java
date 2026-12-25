package com.coreds.heap;

import java.util.List;

/**
 * Array-backed Binary Min-Heap with Floyd's O(n) buildHeap.
 * Theory: theory/03_heaps_and_trees.md
 */
public class BinaryMinHeap<T extends Comparable<T>> {
    public BinaryMinHeap() {
    }

    public static <T extends Comparable<T>> BinaryMinHeap<T> heapify(List<T> items) {
        throw new UnsupportedOperationException("TODO: implement BinaryMinHeap.heapify");
    }

    public int size() {
        throw new UnsupportedOperationException("TODO: implement BinaryMinHeap.size");
    }

    public boolean isEmpty() {
        return size() == 0;
    }

    public void push(T value) {
        throw new UnsupportedOperationException("TODO: implement BinaryMinHeap.push");
    }

    public T pop() {
        throw new UnsupportedOperationException("TODO: implement BinaryMinHeap.pop");
    }

    public T peek() {
        throw new UnsupportedOperationException("TODO: implement BinaryMinHeap.peek");
    }
}
