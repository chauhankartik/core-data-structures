# 05 — Systems & Range Structures

Covers: **LRU Cache**, **Fenwick Tree (BIT)**, **Segment Tree**, **Bloom Filter**.
Plus pointers to Phase 6 structures: **Skip List**, **B-Tree / B+Tree**.

---

## 1. LRU Cache (`lru_cache` / `LruCache<K, V>`)

Bounded cache that evicts the **Least Recently Used** key when full.

### Composition (Two Core Structures Working Together)
```text
HashMap<Key, Node*>   -->   O(1) lookup of doubly linked list node
DoublyLinkedList      -->   O(1) move-to-front & O(1) evict-from-tail
```

### Invariant
- `head.next` is always the **most recently used (MRU)** entry.
- `tail.prev` is always the **least recently used (LRU)** entry.
- Every live key exists in **both** the hash map and the list — exact 1:1 bijection.
- `0 <= size <= capacity`.

### Operations
- `get(key)`: lookup node in map → if missing return miss; else move node to MRU front and return value. (`O(1)`)
- `put(key, val)`:
  - If key exists: update value + move node to MRU front.
  - Else: if `size == capacity`, unlink `tail.prev`, remove its key from the map, and reuse/free the node. Allocate/insert new node at MRU front + insert into map. (`O(1)`)

*(Pitfall: always store `key` inside the list node so when evicting `tail.prev`, you know which key to delete from the hash map!)*

---

## 2. Fenwick Tree / Binary Indexed Tree (`fenwick_tree` / `FenwickTree`)

Compact structure for **point updates** and **prefix/range sums** over a numeric array.

### The Bit Trick (`i & -i`)
Uses **1-based indexing** internally (`tree[1..n]`). For index `i`, `lsb(i) = i & (-i)` isolates its lowest set bit (in two's complement arithmetic).
`tree[i]` stores the sum of the range `(i - lsb(i), i]` of length `lsb(i)`.

### Operations
- `add(idx, delta)` (1-based):
  ```text
  for (i = idx; i <= n; i += i & -i) tree[i] += delta
  ```
- `prefix_sum(idx)` (1-based):
  ```text
  sum = 0
  for (i = idx; i > 0; i -= i & -i) sum += tree[i]
  ```
- `range_sum(l, r)` (inclusive): `prefix_sum(r) - prefix_sum(l - 1)`.

### Tradeoffs vs Segment Tree
- Half the memory (`n + 1` elements vs `2n`–`4n`), tiny constant factor, ~10 lines of code.
- Requires an **invertible** operation (addition, XOR). Cannot directly answer range `min`/`max`!

---

## 3. Segment Tree (`segment_tree` / `SegmentTree`)

Handles **any associative range query** (`sum`, `min`, `max`, `gcd`, matrices) with `O(log n)` point updates and `O(log n)` range queries.

### Iterative Bottom-Up Layout (`2 * n` Array!)
Stores leaves at indices `[n .. 2n - 1]` and internal nodes at `[1 .. n - 1]`.
- Parent of `i`: `i >> 1`
- Children of `i`: `2*i` and `2*i + 1`
- Build: copy input to `tree[n..2n-1]`, then for `i = n-1` down to `1`: `tree[i] = combine(tree[2*i], tree[2*i+1])`. (`O(n)`)
- Update `pos` to `val`: set `tree[pos + n] = val`, walk `i >>= 1` recomputing parent. (`O(log n)`)
- Query half-open `[l, r)`:
  ```text
  l += n; r += n;
  while (l < r):
      if (l is odd)  { acc = combine(acc, tree[l++]); }
      if (r is odd)  { acc = combine(acc, tree[--r]); }
      l >>= 1; r >>= 1;
  ```

Zero recursion, exact `2n` memory, fast cache behavior! (Notice for non-commutative merges, accumulate left and right separately.)

---

## 4. Bloom Filter (`bloom_filter` / `BloomFilter`)

Probabilistic bit-array set membership filter used in databases (RocksDB/LevelDB SSTables, Cassandra, Chrome Safe Browsing).

### Guarantees
- **If it says NO**: the item is **100% definitely NOT in the set** (zero false negatives).
- **If it says YES**: the item is *probably* in the set (tunable false-positive rate `p`).
- Standard Bloom filters do **not** support deletion (clearing a bit could affect another key; use a *Counting Bloom Filter* if deletion is required).

### Optimal Sizing Math
Given expected items `n` and target false-positive probability `p`:
- Bit count:
  $$m = \left\lceil -\frac{n \ln p}{(\ln 2)^2} \right\rceil$$
- Hash function count:
  $$k = \max\left(1, \operatorname{round}\left(\frac{m}{n} \ln 2\right)\right)$$

### Double Hashing Trick (Kirsch & Mitzenmacher, 2006)
Instead of writing `k` independent hash functions, compute just **two** independent hashes `h1` and `h2`:
$$g_i(x) = (h_1(x) + i \cdot h_2(x)) \bmod m \quad \text{for } i = 0, \dots, k-1$$
With `h1` and `h2` well-mixed, this achieves the same asymptotic false-positive rate as `k` independent hashes!

---

## 5. Phase 6 Previews

- **Skip List**: Layered linked lists where each node is promoted to level `i+1` with probability `p = 0.5` (or `0.25` in Redis sorted sets). Expected `O(log n)` search/insert/delete without tree rotations — great for lock-free concurrent maps.
- **B-Tree / B+Tree**: High-branching-factor balanced tree sized to CPU cache lines or disk pages (4 KB / 16 KB). Standard backbone of PostgreSQL, InnoDB, SQLite, and filesystems.
