#ifndef CORE_DS_GRAPH_H
#define CORE_DS_GRAPH_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Weighted Graph represented via Adjacency List.
 * Supports directed or undirected graphs, BFS, DFS, Kahn's topological sort,
 * Dijkstra's shortest paths (non-negative weights), and Kruskal's MST.
 * Theory: theory/04_graphs.md
 */
#define GRAPH_INF INT64_MAX

typedef struct {
    size_t to;
    int64_t weight;
} GraphEdge;

typedef struct {
    GraphEdge *edges;
    size_t size;
    size_t capacity;
} AdjList;

typedef struct {
    size_t vertices;
    bool directed;
    AdjList *adj;
} Graph;

bool    graph_init(Graph *g, size_t vertices, bool directed);
void    graph_free(Graph *g);
bool    graph_add_edge(Graph *g, size_t u, size_t v, int64_t weight);

/* Writes BFS visitation order starting at src into out; returns count visited. */
size_t  graph_bfs(const Graph *g, size_t src, size_t *out, size_t max_out);

/* Writes DFS visitation order starting at src into out; returns count visited. */
size_t  graph_dfs(const Graph *g, size_t src, size_t *out, size_t max_out);

/* Returns false if graph has a cycle (or is undirected); writes V vertices to out. */
bool    graph_topo_sort(const Graph *g, size_t *out);

/* Writes shortest distances from src into dist[0..V-1] (GRAPH_INF if unreachable). */
bool    graph_dijkstra(const Graph *g, size_t src, int64_t *dist);

/* Returns false if graph is directed or disconnected; writes total MST weight. */
bool    graph_kruskal_mst(const Graph *g, int64_t *out_total_weight);

#endif /* CORE_DS_GRAPH_H */
