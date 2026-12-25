# 01 — Linear & Contiguous Structures

Covers: **Dynamic Array**, **Singly & Doubly Linked Lists**, **Stack**, **Circular Deque**, **Ring Buffer**.

---

## 1. Dynamic Array (`dyn_array` / `DynamicArray<T>`)

### Representation
A heap buffer paired with two integers:
- `size`: number of live elements (`0 <= size <= capacity`)
- `capacity`: total allocated slots

### Why Geometric Growth?
Growing by a constant (+10 slots) gives total copy cost $\sum_{k=1}^{n/10} 10k = \Theta(n^2)$, i.e., `O(n)` per push.
Growing by a factor $r > 1$ (commonly $2$ or $1.5$) yields geometric series cost:
$$n + \frac{n}{r} + \frac{n}{r^2} + \dots < \frac{r}{r-1} n = O(n)$$
So `push_back` is `O(1)` amortized.
- $r = 2$: fewer reallocs, up to 50% wasted capacity.
- $r = 1.5$: allows previously freed chunks to be reused by allocators (memory fragmentation friendlier).

### Invariants
- `0 <= size <= capacity`
- `size > 0` implies `data != NULL`
- Shrinking triggers only when `size <= capacity / 4` (with a sensible minimum capacity floor, e.g., `8`).

### C vs Java
- **C**: `dyn_array.c` manages `int64_t *data` (or generic `void *` with `elem_size` — this repo uses `int64_t` first so memory arithmetic stays crystal clear; try converting to `void *` + `memcpy` as a follow-up).
- **Java**: `Object[] data` cast to `T`. Must clear `data[--size] = null` on pop/remove to avoid memory leaks via retained references.

---

## 2. Singly & Doubly Linked Lists (`linked_list` / `SinglyLinkedList<T>`, `DoublyLinkedList<T>`)

### Layout
- **Singly**: `[value | next]` — 16 bytes/node in C (8 + 8). Supports `O(1)` push/pop front, `O(1)` push back (with `tail`), `O(n)` pop back (must find predecessor of `tail`).
- **Doubly**: `[prev | value | next]` — 24 bytes/node in C. Supports `O(1)` push/pop at both ends and `O(1)` unlink given a **node handle**.

### Sentinel (Dummy) Nodes
Keeping permanent `head` and `tail` sentinel nodes eliminates almost every `if (node == head)` / `if (node == tail)` / `if (empty)` branch in a doubly linked list.
```text
[head sentinel] <-> [node 0] <-> [node 1] <-> [tail sentinel]
```
Empty list: `head.next == tail && tail.prev == head`.
Wait — know both ways: sentinel nodes are also the secret to making `LRU Cache` unlink/move-to-front clean and bug-free!

### Invariants (Doubly Linked)
- `head == NULL && tail == NULL && size == 0` OR both non-null with `head->prev == NULL`, `tail->next == NULL`.
- For every adjacent pair `(u, v)`: `u->next == v && v->prev == u`.
- Exact node count equals `size`.

### Cache Reality
Traversing a linked list is typically **5–20× slower** than a dynamic array of the same length due to pointer chasing and allocator overhead. Use linked lists primarily when you require:
- `O(1)` splicing/unlinking with stable node pointers (e.g., LRU cache, OS intrusive lists, allocators).
- Zero-copy concatenation.

---

## 3. Stack & Circular Deque (`stack_queue` / `ArrayStack<T>`, `ArrayDeque<T>`)

### Stack (LIFO)
A dynamic array restricted to `push`, `pop`, `peek` at the back. Every operation is `O(1)` amortized (no shifting ever).

### Circular Deque (Double-Ended Queue)
Naive array queue shifts elements on `pop_front` → `O(n)`. Instead, store a logical window wrapping around a backing buffer:
- `head`: index of the front element
- `size`: count of live elements (`0 <= size <= capacity`)
- Back index is `(head + size) % capacity` (Wait: prefer `size` over storing `tail` to avoid the ambiguous `head == tail` full-vs-empty state!).

Wrapping movement:
- `push_front`: `head = (head + capacity - 1) % capacity`
- `pop_front`: read `data[head]`, then `head = (head + 1) % capacity`
- `push_back`: write `data[(head + size) % capacity]`, `size++`
- `pop_back`: `size--`, read `data[(head + size) % capacity]`

### Resizing a Circular Buffer
You **cannot** just call `realloc` and hope wrapped elements stay contiguous! You must linearize into the new buffer:
```text
new[i] = old[(head + i) % old_cap]   for i in 0..size-1
head = 0
```

---

## 4. Ring Buffer (`ring_buffer` / `RingBuffer<T>`)

A **fixed-capacity** FIFO queue used heavily in systems programming: audio/video pipelines, network packet buffers, Linux `kfifo`, logging queues, SPSC lock-free queues.

### Why Fixed Capacity?
- **Deterministic latency**: zero heap allocations on the hot path.
- **Bounded memory & backpressure**: callers handle `full` explicitly (return `false` / reject, or overwrite oldest).

### Power-of-Two Optimization
When `capacity` is a power of two ($2^k$):
```text
index % capacity  ===  index & (capacity - 1)
```
Bitwise AND avoids integer division (which takes ~10–40 CPU cycles vs 1 cycle for AND).
Alternatively, keep `capacity` arbitrary and use `%` — or round capacity up to the next power of 2 and document it.

### Two Classic Full/Empty Disambiguations
1. Store `size` explicitly (`0 <= size <= cap`).
2. Keep monotonically increasing `read_idx` and `write_idx` (wrapping on `uint64_t`): `size = write_idx - read_idx` (works naturally with unsigned arithmetic if `cap` is a power of 2!).

| Structure | Random Access | Push Front | Push Back | Pop Front | Pop Back |
|---|---|---|---|---|---|
| Dynamic Array | `O(1)` | `O(n)` | `O(1)*` | `O(n)` | `O(1)*` |
| Singly Linked List | `O(n)` | `O(1)` | `O(1)` (with tail) | `O(1)` | `O(n)` |
| Doubly Linked List | `O(n)` | `O(1)` | `O(1)` | `O(1)` | `O(1)` |
| Circular Deque | `O(1)` | `O(1)*` | `O(1)*` | `O(1)*` | `O(1)*` |
| Ring Buffer | — | — | `O(1)` | `O(1)` | — |

`*` amortized.
