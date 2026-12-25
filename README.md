# Core Data Structures (C & Java)

A hands-on, from-scratch project for implementing **foundational computer science data structures** in both **C11** and **Java 11**, paired with **theory guides** covering invariants, memory layout, cache locality, amortized analysis, and C-vs-JVM tradeoffs.

This is **not** an interview-prep / LeetCode repo. Every module is a reusable data structure with an explicit contract, invariant checklist, and unit test suite. You write every implementation yourself.

---

## Why C *and* Java?

Implementing each structure in both languages exposes what high-level runtimes hide:

| Aspect | C11 | Java 11 |
|---|---|---|
| Memory model | Manual `malloc`/`realloc`/`free`, explicit ownership | Garbage-collected heap, reference semantics |
| Generic storage | `void *`, `int64_t`, or typed structs (`element_size`) | Generics with type erasure + object boxing |
| Cache behavior | Contiguous flat arrays, value structs in-line | Arrays of object references (pointer chasing) |
| Error handling | Return codes (`bool` / `int` / status enum) | Checked/unchecked exceptions (`NoSuchElementException`, etc.) |
| Safety checks | AddressSanitizer + UBSan (`make san-c`) | Runtime bounds/null checks |

---

## Curriculum & Progress

Read the matching theory doc before implementing each phase.

### Phase 1 — Linear & Contiguous Memory
Theory: [00_memory_and_complexity.md](theory/00_memory_and_complexity.md) · [01_linear_structures.md](theory/01_linear_structures.md)

- [ ] **Dynamic Array** — `c/src/dyn_array.c` · `java/.../linear/DynamicArray.java`
- [ ] **Linked Lists (Singly & Doubly)** — `c/src/linked_list.c` · `java/.../linear/SinglyLinkedList.java`, `DoublyLinkedList.java`
- [ ] **Stack & Circular Deque** — `c/src/stack_queue.c` · `java/.../linear/ArrayStack.java`, `ArrayDeque.java`
- [ ] **Ring Buffer (Bounded Queue)** — `c/src/ring_buffer.c` · `java/.../linear/RingBuffer.java`

### Phase 2 — Hashing
Theory: [02_hashing.md](theory/02_hashing.md)

- [ ] **Hash Map (Chaining & Open Addressing)** — `c/src/hash_map.c` · `java/.../hashing/ChainingHashMap.java`, `OpenAddressingHashMap.java`

### Phase 3 — Heaps, Trees & Disjoint Sets
Theory: [03_heaps_and_trees.md](theory/03_heaps_and_trees.md)

- [ ] **Binary Min-Heap** — `c/src/binary_heap.c` · `java/.../heap/BinaryMinHeap.java`
- [ ] **Binary Search Tree** — `c/src/bst.c` · `java/.../tree/BinarySearchTree.java`
- [ ] **AVL Tree** — `c/src/avl_tree.c` · `java/.../tree/AvlTree.java`
- [ ] **Trie (Prefix Tree)** — `c/src/trie.c` · `java/.../tree/Trie.java`
- [ ] **Disjoint Set (Union-Find)** — `c/src/union_find.c` · `java/.../tree/DisjointSet.java`

### Phase 4 — Graphs
Theory: [04_graphs.md](theory/04_graphs.md)

- [ ] **Weighted Graph (Adj List, BFS, DFS, Topo Sort, Dijkstra, Kruskal)** — `c/src/graph.c` · `java/.../graph/Graph.java`

### Phase 5 — Systems & Range Structures
Theory: [05_systems_structures.md](theory/05_systems_structures.md)

- [ ] **LRU Cache** — `c/src/lru_cache.c` · `java/.../systems/LruCache.java`
- [ ] **Fenwick Tree (BIT)** — `c/src/fenwick_tree.c` · `java/.../systems/FenwickTree.java`
- [ ] **Segment Tree** — `c/src/segment_tree.c` · `java/.../systems/SegmentTree.java`
- [ ] **Bloom Filter** — `c/src/bloom_filter.c` · `java/.../systems/BloomFilter.java`

---

## Project Layout

```text
core-data-structures/
├── Makefile              # Top-level runner for both C and Java
├── theory/               # Concept guides, invariants, complexity proofs, memory diagrams
├── c/
│   ├── Makefile          # gcc -std=c11 -Wall -Wextra -Wpedantic (+ ASan/UBSan)
│   ├── include/          # Public headers + standalone test_harness.h
│   ├── src/              # Stubs with TODOs and invariant notes (implement here)
│   └── tests/            # Unit tests per module
└── java/
    ├── src/com/coreds/   # Stubs organized by package (implement here)
    └── tests/com/coreds/ # Zero-dependency test runner & suite
```

---

## Quick Start

Everything builds with standard **GNU Make**, **gcc**, and **OpenJDK 11** — no external downloads or package managers required.

### Run a single C module
```bash
make test-c MODULE=dyn_array
make san-c MODULE=dyn_array      # With AddressSanitizer + UndefinedBehaviorSanitizer
```

### Run all C tests
```bash
make test-c
make san-c
```

### Run a single Java test suite
```bash
make test-java SUITE=LinearTest
```

### Run all Java tests
```bash
make test-java
```

### Clean build artifacts
```bash
make clean
```

---

## Suggested Workflow for Each Structure

1. Read the corresponding file in `theory/`.
2. Read the contract in `c/include/<module>.h` and `c/tests/test_<module>.c`.
3. Implement `c/src/<module>.c`.
4. Run `make san-c MODULE=<module>` until every test passes with **zero** warnings, leaks, or UB.
5. Implement the mirrored Java class under `java/src/com/coreds/...`.
6. Run `make test-java SUITE=<Suite>Test`.
7. Compare your C and Java implementations: lines of code, ownership/cleanup, cache locality, edge cases, and asymptotic vs constant-factor performance.

---

## Optional Extensions (Phase 6 — After Completing Phases 1–5)

Described in the theory guides as follow-up builds once the core 15 are solid:
- Robin Hood hashing & SwissTable-style open addressing
- Red-Black Tree (2-3-4 tree isomorphism)
- Skip List (probabilistic balanced search)
- B-Tree / B+Tree (page-aligned, disk/cache-friendly indexing)
- Indexed Priority Queue (decrease-key in `O(log n)` for Dijkstra/Prim)
- Rope / Gap Buffer (text editor buffers)
