# 00 — Memory Layout, Complexity & C vs JVM

Before writing a single line of data structure code, it helps to ground everything in how real hardware executes operations.

---

## 1. The RAM Model vs. Real Hardware

Asymptotic analysis assumes every memory read costs `O(1)`. On real CPUs:

| Level | Typical Latency |
|---|---|
| CPU register | ~0.3–0.5 ns |
| L1 cache (32–64 KB) | ~1 ns |
| L2 cache (256 KB–1 MB) | ~4 ns |
| L3 cache (MBs) | ~12–20 ns |
| Main memory (DRAM) | ~60–100 ns |

Cache lines are typically **64 bytes**. Walking a contiguous array of `int64_t` reads 8 elements per cache miss and triggers hardware prefetching. Chasing heap-allocated pointers (linked lists, pointer-based trees) can trigger **one cache miss per node**.

> Rule of thumb: A well-structured `O(n)` contiguous scan frequently beats an `O(log n)` pointer-chasing walk for small-to-medium `n`.

---

## 2. Memory Layout: C vs Java

### C (`int64_t arr[4]`)
```text
+--------+--------+--------+--------+
|   a0   |   a1   |   a2   |   a3   |   32 bytes, 1 cache line, zero header
+--------+--------+--------+--------+
```

### Java (`Long[] arr = new Long[4]`)
On a 64-bit JVM with compressed oops:
- Array object header: 12 bytes + 4-byte length = 16 bytes
- Array body: 4 × 4-byte references = 16 bytes
- Each boxed `Long`: 12-byte header + 8-byte `value` = 20 bytes → padded to **24 bytes**
- Total: ~128 bytes scattered across the heap with an extra pointer dereference per access!

By contrast, `long[]` in Java is contiguous (header + 4 × 8 bytes = 48 bytes). That is why `FenwickTree`, `SegmentTree`, and `BloomFilter` use primitive arrays (`long[]` / `int[]`), while generic collections (`DynamicArray<T>`, `BinaryMinHeap<T>`) store `Object[]` references.

### Struct Padding in C
Fields are aligned to their natural alignment. Ordering fields from largest to smallest eliminates wasted bytes:
```c
// Bad: 24 bytes (7 bytes padding after 'used', 7 after 'len'?)
struct Bad { uint8_t tag; size_t len; uint8_t used; };
// Good: 16 bytes
struct Good { size_t len; uint8_t tag; uint8_t used; };
```

---

## 3. Amortized Analysis

An operation with occasional expensive bursts can still be `O(1)` **amortized** over any sequence of `n` operations.

### Three Proof Techniques
1. **Aggregate method**: Bound the total cost $T(n)$ of `n` operations and divide by `n`.
2. **Accounting (banker's) method**: Charge slightly more for cheap operations, store "credits" on elements, and spend them during expensive ones.
3. **Potential method**: Define $\Phi(D_i) \ge 0$ with $\Phi(D_0) = 0$. The amortized cost is:
   $$\hat{c}_i = c_i + \Phi(D_i) - \Phi(D_{i-1})$$

Example (Dynamic Array doubling):
- Define $\Phi = 2 \cdot \text{size} - \text{cap}$ (when $\text{size} \ge \text{cap}/2$).
- Normal push: $c_i = 1$, $\Delta \Phi = 2 \implies \hat{c}_i = 3 = O(1)$.
- Resize push ($\text{size} = \text{cap} = m$): copies `m` items, inserts 1 ($c_i = m+1$). Capacity doubles to `2m`, so $\Phi$ drops from $m$ to $2$ ($\Delta \Phi = 2 - m$). Thus $\hat{c}_i = (m+1) + (2-m) = 3 = O(1)$.

### Shrinking Trap (Thrashing)
If you double at 100% full and **halve at 50% full**, alternating `push` / `pop` at the boundary causes `O(n)` resize on *every* operation!
Fix: **shrink at 25% full (quarter full)** to keep hysteresis between growth and shrink thresholds.

---

## 4. Invariants & Defensive Contracts

Every data structure is defined by its **representation invariants** — properties that must hold:
- Immediately after initialization
- Before and after every public operation
- Never assumed without checking boundary cases (`n = 0`, `n = 1`, full capacity, duplicate keys, missing keys, `NULL` pointers)

In C, always verify:
1. Allocation failure (`malloc` / `realloc` returns `NULL`) — never overwrite the old pointer with `realloc`'s return value directly:
   ```c
   void *tmp = realloc(ptr, new_bytes);
   if (!tmp) return false;
   ptr = tmp;
   ```
2. Integer overflow in byte size calculation (`if (new_cap > SIZE_MAX / sizeof(*ptr)) return false;`).
3. Ownership clarity: who calls `free`? Document it in the header.
4. No use-after-free, double-free, or dangling pointers (test with `make san-c`).

In Java, always verify:
1. **Loitering**: after `pop()` / `remove()` on an array-backed structure, set the vacated slot to `null` so the GC can reclaim the object.
2. **`equals` / `hashCode` contract**: if `a.equals(b)`, then `a.hashCode() == b.hashCode()`.
3. **`Comparable` consistency**: guard against overflow in comparators (use `Integer.compare(a, b)`, never `a - b`).
