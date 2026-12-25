#include "graph.h"
#include "union_find.h"
#include "binary_heap.h"

#include <stdlib.h>

/* TODO: Implement Graph & core algorithms (see theory/04_graphs.md)
 * - For undirected graphs, add both (u -> v) and (v -> u).
 * - BFS: mark visited ON ENQUEUE.
 * - Kahn's topo sort: return false if output count < vertices (cycle detected).
 * - Dijkstra: reject negative edges (return false); use lazy deletion with a min-heap.
 * - Kruskal: collect unique edges (u < v for undirected), sort by weight, merge via UnionFind.
 */

bool graph_init(Graph *g, size_t vertices, bool directed) {
    (void)g;
    (void)vertices;
    (void)directed;
    return false;
}

void graph_free(Graph *g) {
    (void)g;
}

bool graph_add_edge(Graph *g, size_t u, size_t v, int64_t weight) {
    (void)g;
    (void)u;
    (void)v;
    (void)weight;
    return false;
}

size_t graph_bfs(const Graph *g, size_t src, size_t *out, size_t max_out) {
    (void)g;
    (void)src;
    (void)out;
    (void)max_out;
    return 0;
}

size_t graph_dfs(const Graph *g, size_t src, size_t *out, size_t max_out) {
    (void)g;
    (void)src;
    (void)out;
    (void)max_out;
    return 0;
}

bool graph_topo_sort(const Graph *g, size_t *out) {
    (void)g;
    (void)out;
    return false;
}

bool graph_dijkstra(const Graph *g, size_t src, int64_t *dist) {
    (void)g;
    (void)src;
    (void)dist;
    return false;
}

bool graph_kruskal_mst(const Graph *g, int64_t *out_total_weight) {
    (void)g;
    (void)out_total_weight;
    return false;
}
