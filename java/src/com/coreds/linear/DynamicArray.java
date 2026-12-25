package com.coreds.linear;

/**
 * Contiguous growable array backed by {@code Object[]}.
 * Theory: theory/01_linear_structures.md
 *
 * <p>Invariants:
 * <ul>
 *   <li>0 &lt;= size &lt;= data.length</li>
 *   <li>Double when full; halve only when size &lt;= data.length / 4 (floor 8).</li>
 *   <li>Clear vacated slots to {@code null} to prevent GC loitering.</li>
 * </ul>
 */
public class DynamicArray<T> {
    public DynamicArray() {
        this(8);
    }

    public DynamicArray(int initialCapacity) {
        if (initialCapacity < 1) {
            throw new IllegalArgumentException("initialCapacity must be >= 1");
        }
        // TODO: initialize backing array
    }

    public int size() {
        throw new UnsupportedOperationException("TODO: implement DynamicArray.size");
    }

    public int capacity() {
        throw new UnsupportedOperationException("TODO: implement DynamicArray.capacity");
    }

    public boolean isEmpty() {
        return size() == 0;
    }

    public void pushBack(T value) {
        throw new UnsupportedOperationException("TODO: implement DynamicArray.pushBack");
    }

    public T popBack() {
        throw new UnsupportedOperationException("TODO: implement DynamicArray.popBack");
    }

    public T get(int index) {
        throw new UnsupportedOperationException("TODO: implement DynamicArray.get");
    }

    public void set(int index, T value) {
        throw new UnsupportedOperationException("TODO: implement DynamicArray.set");
    }

    public void insert(int index, T value) {
        throw new UnsupportedOperationException("TODO: implement DynamicArray.insert");
    }

    public T removeAt(int index) {
        throw new UnsupportedOperationException("TODO: implement DynamicArray.removeAt");
    }

    public void clear() {
        throw new UnsupportedOperationException("TODO: implement DynamicArray.clear");
    }
}
