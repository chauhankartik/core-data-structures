package com.coreds.hashing;

/**
 * Hash Map using separate chaining (linked buckets), load factor <= 0.75.
 * Mix hashes with {@code h ^ (h >>> 16)} before masking.
 * Theory: theory/02_hashing.md
 */
public class ChainingHashMap<K, V> {
    public int size() {
        throw new UnsupportedOperationException("TODO: implement ChainingHashMap.size");
    }

    public boolean isEmpty() {
        return size() == 0;
    }

    public void put(K key, V value) {
        throw new UnsupportedOperationException("TODO: implement ChainingHashMap.put");
    }

    public V get(K key) {
        throw new UnsupportedOperationException("TODO: implement ChainingHashMap.get");
    }

    public boolean containsKey(K key) {
        throw new UnsupportedOperationException("TODO: implement ChainingHashMap.containsKey");
    }

    public V remove(K key) {
        throw new UnsupportedOperationException("TODO: implement ChainingHashMap.remove");
    }
}
