package com.coreds.heap;

import java.util.Arrays;
import java.util.List;
import java.util.NoSuchElementException;
import java.util.Objects;

/**
 * Array-backed Binary Min-Heap with Floyd's O(n) buildHeap.
 * Theory: theory/03_heaps_and_trees.md
 */
public class BinaryMinHeap<T extends Comparable<T>> {
    private T[] array;
    private int size;

    public BinaryMinHeap() {
        this(8);
    }

    @SuppressWarnings("unchecked")
    public BinaryMinHeap(int initialCapacity) {
        if (initialCapacity < 0) {
            throw new IllegalArgumentException("initialCapacity must be >= 0");
        }
        this.array = (T[]) new Comparable<?>[initialCapacity];
        this.size = 0;
    }

    public static <T extends Comparable<T>> BinaryMinHeap<T> heapifySlow(List<T> items) {
        Objects.requireNonNull(items, "items must not be null");
        BinaryMinHeap<T> heap = new BinaryMinHeap<>(Math.max(8, items.size()));

        for (T data : items) {
            heap.push(data);
        }
        return heap;
    }

    public static <T extends Comparable<T>> BinaryMinHeap<T> heapify(List<T> items) {
        Objects.requireNonNull(items, "items must not be null");
        BinaryMinHeap<T> heap = new BinaryMinHeap<>(Math.max(8, items.size()));

        for (T data : items) {
            heap.array[heap.size++] = Objects.requireNonNull(data, "item must not be null");
        }
        for (int i = (heap.size / 2) - 1; i >= 0; i--) {
            heap.siftDown(i);
        }
        return heap;
    }

    public int size() {
        return size;
    }

    public boolean isEmpty() {
        return size() == 0;
    }

    public void push(T value) {
        Objects.requireNonNull(value, "value must not be null");
        if (size == array.length) {
            grow();
        }
        array[size] = value;
        size += 1;
        int idx = size - 1;
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (array[parent].compareTo(array[idx]) <= 0) {
                break;
            }
            swap(parent, idx);
            idx = parent;
        }
    }

    public T pop() {
        if (size == 0) {
            throw new NoSuchElementException("Heap is empty");
        }
        T data = array[0];
        swap(0, size - 1);
        size -= 1;
        array[size] = null;
        siftDown(0);
        return data;
    }

    public T peek() {
        return size > 0 ? array[0] : null;
    }

    private void siftDown(int idx) {
        while (2 * idx + 1 < size) {
            int left = 2 * idx + 1;
            int right = left + 1;
            int smallest = left;

            if (right < size && array[right].compareTo(array[left]) < 0) {
                smallest = right;
            }
            if (array[idx].compareTo(array[smallest]) <= 0) {
                break;
            }
            swap(idx, smallest);
            idx = smallest;
        }
    }

    private void grow() {
        int newCap = array.length == 0 ? 8 : array.length * 2;
        array = Arrays.copyOf(array, newCap);
    }

    private void swap(int i, int j) {
        T temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}
