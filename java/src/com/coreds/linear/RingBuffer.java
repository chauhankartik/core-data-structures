package com.coreds.linear;

/**
 * Fixed-capacity bounded FIFO Ring Buffer (no allocations on offer/poll).
 * Theory: theory/01_linear_structures.md
 */
public class RingBuffer<T> {
    private final int capacity;

    public RingBuffer(int capacity) {
        if (capacity < 1) {
            throw new IllegalArgumentException("capacity must be >= 1");
        }
        this.capacity = capacity;
        // TODO: initialize fixed backing array
    }

    public int capacity() {
        return capacity;
    }

    public int size() {
        throw new UnsupportedOperationException("TODO: implement RingBuffer.size");
    }

    public boolean isEmpty() {
        return size() == 0;
    }

    public boolean isFull() {
        return size() == capacity;
    }

    public boolean offer(T value) {
        throw new UnsupportedOperationException("TODO: implement RingBuffer.offer");
    }

    public void pushOverwrite(T value) {
        throw new UnsupportedOperationException("TODO: implement RingBuffer.pushOverwrite");
    }

    public T poll() {
        throw new UnsupportedOperationException("TODO: implement RingBuffer.poll");
    }

    public T peek() {
        throw new UnsupportedOperationException("TODO: implement RingBuffer.peek");
    }
}
