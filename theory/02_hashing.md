# 02 — Hash Tables

Covers: **Hash Functions**, **Separate Chaining**, **Open Addressing (Linear Probing + Tombstones)**, **Resizing**, **Load Factor**.

---

## 1. The Core Idea

Map a large key universe $U$ into a compact table of $m$ buckets (`0 .. m-1`) using a deterministic hash function $h: U \to [0, 2^{64})$.

### Properties of a Good Hash Function
1. **Deterministic**: equal keys produce equal hashes.
2. **Uniform / Avalanche**: flipping 1 input bit flips each output bit with probability ~0.5.
3. **Fast**: `O(key length)`.

For strings in C, **FNV-1a** (64-bit) is simple and solid for learning:
```text
hash = 14695981039346656037ULL
for byte b in key:
    hash ^= b
    hash *= 1099511628211ULL
```
For integers, a splitmix64 finalizer breaks sequential-key patterns (`0, 1, 2, 3...`).
(For adversarial/untrusted inputs in production, use a keyed cryptographic-strength PRF like SipHash to prevent HashDoS attacks.)

---

## 2. Collision Resolution #1: Separate Chaining

Each bucket stores a linked list (or small dynamic bucket) of entries hashing to that index.

### Complexity (load factor $\alpha = n / m$)
Under Simple Uniform Hashing:
- Expected unsuccessful lookup: $1 + \alpha$
- Expected successful lookup: $1 + \frac{\alpha}{2}$
- Resizing when $\alpha > 0.75$ keeps expected cost `O(1)`.

### Tradeoffs
- Simple deletion (just unlink node).
- Graceful degradation when $\alpha > 1$.
- Cons: extra heap allocation per entry, poor cache locality (pointer chasing).

---

## 3. Collision Resolution #2: Open Addressing (Linear Probing)

All entries live **directly inside one flat array**! On collision at slot `i`, probe:
$$i, (i+1) \bmod m, (i+2) \bmod m, \dots$$

### Slot States
Every slot has one of three states:
1. `EMPTY` — never occupied (terminates search immediately)
2. `OCCUPIED` — holds a live `(key, value)` pair
3. `TOMBSTONE` (deleted) — previously occupied, now vacant:
   - Search **continues past** tombstones (otherwise you break probe chains!).
   - Insert **remembers the first tombstone** seen, keeps searching to verify the key doesn't already exist, and inserts at the tombstone if it's a new key.

### Why Tombstones Matter (and Their Trap)
If you delete heavily without inserting, the table fills with tombstones even when `size` is small! Search degrades to `O(m)` because every probe walks over tombstones until hitting `EMPTY`.

**Fix**: track `tombstones` separately! Rehash when:
$$(\text{size} + \text{tombstones}) / \text{capacity} > \alpha_{\max}$$
(e.g., $\alpha_{\max} = 0.70$). Grow capacity if `size / capacity > 0.5`; otherwise rehash at the **same** capacity just to purge tombstones!

### Primary Clustering
Linear probing suffers from *primary clustering*: long runs of occupied slots grow faster than short runs because larger runs capture more random hashes.
At load factor $\alpha$, expected probe length for linear probing (Knuth):
- Successful: $\frac{1}{2}\left(1 + \frac{1}{1-\alpha}\right)$
- Unsuccessful: $\frac{1}{2}\left(1 + \frac{1}{(1-\alpha)^2}\right)$

At $\alpha = 0.5$, average search is only 1.5 probes. At $\alpha = 0.9$, unsuccessful search jumps to **50.5 probes**!

### C vs Java
- **C**: `hash_map.c` lets you build open addressing over a flat `Entry *slots` array with explicit `state` enum and owned string keys (`strdup` / `free`).
- **Java**: `ChainingHashMap<K, V>` and `OpenAddressingHashMap<K, V>` use `key.hashCode()` mixed through a spreader (just like `java.util.HashMap` does `h ^ (h >>> 16)` to avoid weak low bits when masking by `cap - 1`).

---

## 4. Going Deeper (Phase 6 Extensions)
- **Backward-Shift Deletion**: eliminates tombstones by shifting subsequent entries backward when safe.
- **Robin Hood Hashing**: swap on insert if the new entry has a larger probe distance (PSL) than the occupant → dramatically lowers variance.
- **SwissTable / Abseil `flat_hash_map`**: 1-byte metadata control array searched 16 slots at a time using SIMD instructions.
- **Java `HashMap` treeification**: converts long collision buckets (> 8 nodes when capacity ≥ 64) into Red-Black trees to cap worst-case lookup at `O(log n)`.
