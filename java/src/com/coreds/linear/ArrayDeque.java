package com.coreds.linear;

/**
 * Resizable circular buffer double-ended queue.
 * Linearize elements into the new backing array on resize!
 * Theory: theory/01_linear_structures.md
 */
public class ArrayDeque<T> {
    public int size() {
        throw new UnsupportedOperationException("TODO: implement ArrayDeque.size");
    }

    public boolean isEmpty() {
        return size() == 0;
    }

    public void pushFront(T value) {
        throw new UnsupportedOperationException("TODO: implement ArrayDeque.pushFront");
    }

    public void pushBack(T value) {
        throw new UnsupportedOperationException("TODO: implement ArrayDeque.pushBack");
    }

    public T popFront() {
        throw new UnsupportedOperationException("TODO: implement ArrayDeque.popFront");
    }

    public T popBack() {
        throw new UnsupportedOperationException("TODO: implement ArrayDeque.popBack");
    }

    public T peekFront() {
        throw new UnsupportedOperationException("TODO: implement ArrayDeque.peekFront");
    }

    public T peekBack() {
        throw new UnsupportedOperationException("TODO: implement ArrayDeque.peekBack");
    }
}
