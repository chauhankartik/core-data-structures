# 04 — Graphs & Core Algorithms

Covers: **Representations**, **BFS & DFS**, **Topological Sort**, **Dijkstra's Algorithm**, **Kruskal's MST**.

---

## 1. Representations

For graph $G = (V, E)$:

| Representation | Space | Check edge `(u, v)` | Iterate neighbors of `u` | Best for |
|---|---|---|---|---|
| Adjacency Matrix | $O(V^2)$ | $O(1)$ | $O(V)$ | Dense graphs ($E \approx V^2$) |
| Adjacency List | $O(V + E)$ | $O(\deg(u))$ | $O(\deg(u))$ | Sparse graphs (most real graphs) |
| Compressed Sparse Row (CSR) | $O(V + E)$ | $O(\log \deg(u))$ | $O(\deg(u))$ | Static high-performance / cache-critical graphs |

This project uses an **adjacency list** storing weighted edges `(to, weight)` with a `directed` flag. For undirected graphs, adding `(u, v, w)` inserts both `u -> v` and `v -> u`.

---

## 2. Traversals: BFS & DFS

- **BFS** (FIFO queue): explores vertices in non-decreasing order of **edge count (unweighted distance)** from `src`. Mark vertices `visited` **when enqueuing**, never when dequeuing, to prevent duplicate enqueues!
  - Time: `O(V + E)`, Space: `O(V)`.
- **DFS** (recursion or explicit stack): explores as deep as possible before backtracking. Classifies edges into tree, back, forward, and cross edges.
  - Time: `O(V + E)`, Space: `O(V)`.
  - Note: in deep graphs ($V \sim 10^5$), recursion can overflow the call stack — an explicit stack is safer in systems code.

---

## 3. Topological Sort (Kahn's Algorithm)

Defined only for **Directed Acyclic Graphs (DAGs)**.

### Algorithm
1. Compute `in_degree[v]` for every vertex `v`.
2. Enqueue all vertices with `in_degree == 0`.
3. Repeatedly dequeue `u`, append `u` to result, and decrement `in_degree[v]` for each outgoing edge `u -> v`. If `in_degree[v]` becomes `0`, enqueue `v`.
4. **Cycle detection**: if `result.size < V`, the graph contains a directed cycle!

Time: `O(V + E)`.

---

## 4. Shortest Paths: Dijkstra's Algorithm

Finds shortest path distances from `src` to all reachable vertices when **all edge weights are non-negative ($w \ge 0$)**.

### Why Non-Negative Weights?
Dijkstra commits the minimum tentative vertex `u` greedily. If negative edges existed, a later longer prefix followed by a negative edge could beat an already-settled vertex! (Use **Bellman-Ford**, `O(VE)`, when negative edges are allowed.)

### Lazy Deletion Pattern (with Standard Binary Heap)
Without an indexed PQ (`decrease-key`), simply push a new `(new_dist, v)` pair whenever relaxing edge `(u, v)`.
When popping `(d, u)`:
```text
if d > dist[u]: continue    // stale entry, skip
```
- Time: `O((V + E) log V)`
- Space: `O(V + E)`

*(Extension: build an Indexed Binary Heap later to eliminate stale entries and reduce heap size to `O(V)`.)*

---

## 5. Minimum Spanning Tree: Kruskal's Algorithm

Connects all vertices of a weighted **undirected** graph with minimum total edge weight and no cycles.

### Algorithm (Greedy + Union-Find)
1. Sort all edges by ascending weight (`O(E log E)`).
2. Initialize a `DisjointSet` of size `V`.
3. For each edge `(u, v, w)`: if `union(u, v)` succeeds (they were in different components), include the edge in the MST and add `w` to total weight.
4. Stop once `V - 1` edges are chosen.

### Cut Property (Why It's Optimal)
For any partition (cut) of the vertices, the minimum-weight edge crossing the cut belongs to some MST. Kruskal always selects the lightest edge connecting two separate components, never violating the cut property.

Time: `O(E log E)` (since $E \le V^2$, equivalent to `O(E log V)`).
