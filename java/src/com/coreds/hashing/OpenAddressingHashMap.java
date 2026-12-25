package com.coreds.hashing;

/**
 * Hash Map using open addressing with linear probing and tombstones.
 * Rehash when (size + tombstones) / capacity > 0.70.
 * Theory: theory/02_hashing.md
 */
public class OpenAddressingHashMap<K, V> {
    public int size() {
        throw new UnsupportedOperationException("TODO: implement OpenAddressingHashMap.size");
    }

    public boolean isEmpty() {
        return size() == 0;
    }

    public void put(K key, V value) {
        throw new UnsupportedOperationException("TODO: implement OpenAddressingHashMap.put");
    }

    public V get(K key) {
        throw new UnsupportedOperationException("TODO: implement OpenAddressingHashMap.get");
    }

    public boolean containsKey(K key) {
        throw new UnsupportedOperationException("TODO: implement OpenAddressingHashMap.containsKey");
    }

    public V remove(K key) {
        throw new UnsupportedOperationException("TODO: implement OpenAddressingHashMap.remove");
    }
}
