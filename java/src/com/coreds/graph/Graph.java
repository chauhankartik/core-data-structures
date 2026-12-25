package com.coreds.graph;

import java.util.List;
import java.util.OptionalLong;

/**
 * Weighted Graph backed by an adjacency list.
 * Supports BFS, DFS, Kahn's topological sort, Dijkstra, and Kruskal's MST.
 * Theory: theory/04_graphs.md
 */
public class Graph {
    public static final long INF = Long.MAX_VALUE;

    private final int vertices;
    private final boolean directed;

    public Graph(int vertices, boolean directed) {
        if (vertices < 0) {
            throw new IllegalArgumentException("vertices must be >= 0");
        }
        this.vertices = vertices;
        this.directed = directed;
        // TODO: initialize adjacency list
    }

    public int vertices() {
        return vertices;
    }

    public boolean isDirected() {
        return directed;
    }

    public void addEdge(int u, int v, long weight) {
        throw new UnsupportedOperationException("TODO: implement Graph.addEdge");
    }

    public List<Integer> bfs(int src) {
        throw new UnsupportedOperationException("TODO: implement Graph.bfs");
    }

    public List<Integer> dfs(int src) {
        throw new UnsupportedOperationException("TODO: implement Graph.dfs");
    }

    /** Returns empty list if graph contains a cycle or is undirected. */
    public List<Integer> topologicalSort() {
        throw new UnsupportedOperationException("TODO: implement Graph.topologicalSort");
    }

    /** Returns shortest distances from src (Graph.INF if unreachable). */
    public long[] dijkstra(int src) {
        throw new UnsupportedOperationException("TODO: implement Graph.dijkstra");
    }

    /** Returns total MST weight, or empty if directed or disconnected. */
    public OptionalLong kruskalMstWeight() {
        throw new UnsupportedOperationException("TODO: implement Graph.kruskalMstWeight");
    }
}
