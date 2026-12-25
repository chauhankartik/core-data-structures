# 03 — Heaps, Trees & Disjoint Sets

Covers: **Binary Min-Heap**, **BST**, **AVL Tree**, **Trie**, **Disjoint Set (Union-Find)**.

---

## 1. Binary Min-Heap (`binary_heap` / `BinaryMinHeap<T>`)

A **complete binary tree** stored implicitly in a flat array — zero child pointers!

### Index Arithmetic (0-based)
- `parent(i) = (i - 1) / 2`
- `left(i)   = 2 * i + 1`
- `right(i)  = 2 * i + 2`

### Heap Invariant
For every non-root index `i`:
$$\text{arr}[\text{parent}(i)] \le \text{arr}[i]$$

### Operations
- `peek`: `arr[0]` → `O(1)`
- `push`: append at `size`, `sift_up` → `O(log n)`
- `pop`: save `arr[0]`, move `arr[size-1]` to `0`, `sift_down` → `O(log n)`
- **Floyd's `heapify` (`build_heap`)**: call `sift_down` from `i = size/2 - 1` down to `0` → **`O(n)`**, NOT `O(n log n)`!
  - Proof sketch: half the nodes are leaves (0 work), 1/4 are height 1 (≤ 1 swap), 1/8 are height 2 (≤ 2 swaps):
    $$\sum_{h=0}^{\lfloor \log_2 n \rfloor} \frac{n}{2^{h+1}} \cdot h \le n \sum_{h=0}^{\infty} \frac{h}{2^{h+1}} = n$$

### Why Floyd's `heapify` Beats `n × push`
The difference comes from **where most nodes live** in a complete binary tree:

| Approach | Bottom half (`n/2` leaves) | Root (1 node) | Worst-case total |
|---|---|---|---|
| `n` × `push` (`sift_up`) | Each can climb up to `log n` levels | `0` levels | **`O(n log n)`** |
| Floyd's `heapify` (`sift_down`) | `0` work (leaves are already valid heaps) | Can sink up to `log n` levels | **`O(n)`** |

Copying directly into the backing array and running `sift_down` bottom-up also avoids repeated capacity checks and resizing inside `push`.

> Tip: In `sift_down`, find the smaller of `left` and `right` (if they exist), compare with parent, swap if smaller, continue until invariant holds.

---

## 2. Binary Search Tree (`bst` / `BinarySearchTree<K, V>`)

### Invariant
For every node `x`:
- Every key in `x.left` is strictly `< x.key`
- Every key in `x.right` is strictly `> x.key`

(Inorder traversal visits keys in strictly sorted order.)

### Deletion (3 Cases)
1. **Leaf** (0 children): detach and free.
2. **1 child**: splice the single child into the parent's slot.
3. **2 children**: find the **inorder successor** `s` (minimum node in `x.right`), copy `s.key`/`s.value` into `x`, then delete `s` from `x.right` (which is guaranteed to have at most 1 child!).

### Weakness
Inserting sorted data degenerates a plain BST into a linked list of height `n`, turning `O(log n)` operations into `O(n)`. That motivates self-balancing trees (AVL / Red-Black).

---

## 3. AVL Tree (`avl_tree` / `AvlTree<K, V>`)

First self-balancing BST (Adelson-Velsky & Landis, 1962).

### Invariant
Every node stores its `height` (`height(NULL) = 0`, leaf height = `1`).
$$\text{bf}(x) = \text{height}(x.\text{left}) - \text{height}(x.\text{right}) \in \{-1, 0, +1\}$$

### Height Bound Proof
Let $N(h)$ be the minimum number of nodes in an AVL tree of height $h$:
- $N(0) = 0, N(1) = 1$
- $N(h) = 1 + N(h-1) + N(h-2)$ (Fibonacci-like!)
This forces $N(h) \ge \phi^h / \sqrt{5} - 1$, so:
$$h \le 1.44 \log_2(n + 2) - 0.328 = O(\log n)$$

### The 4 Rotation Cases
After inserting/deleting and updating heights bottom-up:

| Condition | Case | Fix |
|---|---|---|
| `bf > 1` and `bf(left) >= 0` | LL (Left-Left) | `rotate_right(node)` |
| `bf > 1` and `bf(left) < 0` | LR (Left-Right) | `node.left = rotate_left(node.left)`, then `rotate_right(node)` |
| `bf < -1` and `bf(right) <= 0` | RR (Right-Right) | `rotate_left(node)` |
| `bf < -1` and `bf(right) > 0` | RL (Right-Left) | `node.right = rotate_right(node.right)`, then `rotate_left(node)` |

Notice the order of height updates in a rotation: update the **old root (now child)** *first*, then the **new root**.

### AVL vs Red-Black Tree
- **AVL**: tighter height bound ($\approx 1.44 \log n$) → faster lookups, slightly more rotations on writes.
- **Red-Black**: looser height bound ($\le 2 \log n$) → at most 2 rotations on insert, 3 on delete → favored by `java.util.TreeMap`, C++ `std::map`, and Linux CFS scheduler.

---

## 4. Trie / Prefix Tree (`trie` / `Trie`)

Stores strings by sharing common prefixes along root-to-node paths.

### Complexity ($L$ = key length, $\Sigma$ = alphabet size)
- `insert`, `contains`, `starts_with`, `delete`: **`O(L)`**, independent of total number of stored keys!
- Space tradeoff: a fixed `children[26]` array costs `26 * 8 = 208` bytes per node in C (even if only 1 child is used!).
- Production variants compress single-child chains (**Radix Tree / Patricia Trie**) to save huge amounts of memory.

### Deletion with Pruning
Only delete a node on the way back up recursion if:
1. It is not the end of another word (`is_end == false`), AND
2. It has zero remaining children.
Wait: if you delete a word that is a *prefix* of another word, just clear `is_end = false` and do NOT remove the node!

---

## 5. Disjoint Set / Union-Find (`union_find` / `DisjointSet`)

Maintains a partition of `{0, 1, ..., n-1}` into disjoint sets supporting:
- `find(x)`: representative root of `x`'s set
- `union(a, b)`: merge the sets containing `a` and `b`
- `connected(a, b)`: `find(a) == find(b)`

### Two Optimizations
1. **Union by rank (or size)**: attach the shallower/smaller tree under the taller/larger root. Alone, guarantees height `O(log n)`.
2. **Path compression**: during `find(x)`, point every visited node directly to the root.

Together (Tarjan, 1975): any sequence of $m$ operations takes:
$$O(m \cdot \alpha(n))$$
where $\alpha(n)$ is the inverse Ackermann function — **≤ 4** for every $n$ that fits in the observable universe.

### Representation Trick
Two flat `int` arrays (`parent[n]` and `rank[n]`) — zero heap nodes, phenomenal cache locality!
(Alternatively, store negative size in `parent[root] = -size` using a single array.)
