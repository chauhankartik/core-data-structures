package com.coreds.systems;

/**
 * O(1) LRU Cache composed of a HashMap and a doubly linked list with sentinels.
 * Implement without extending {@code LinkedHashMap} — build the list links yourself!
 * Theory: theory/05_systems_structures.md
 */
public class LruCache<K, V> {
    public LruCache(int capacity) {
        if (capacity < 1) {
            throw new IllegalArgumentException("capacity must be >= 1");
        }
        // TODO: initialize sentinel nodes and index map
    }

    public int size() {
        throw new UnsupportedOperationException("TODO: implement LruCache.size");
    }

    public V get(K key) {
        throw new UnsupportedOperationException("TODO: implement LruCache.get");
    }

    public void put(K key, V value) {
        throw new UnsupportedOperationException("TODO: implement LruCache.put");
    }
}
