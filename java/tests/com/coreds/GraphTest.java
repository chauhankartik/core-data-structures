package com.coreds;

import com.coreds.graph.Graph;

import java.util.List;
import java.util.OptionalLong;

import static com.coreds.TestRunner.assertEquals;
import static com.coreds.TestRunner.assertTrue;

public class GraphTest {
    public static void runAll(TestRunner r) {
        r.runTest("Graph.bfsDfsTopo", GraphTest::testTraversalsAndTopo);
        r.runTest("Graph.dijkstraKruskal", GraphTest::testDijkstraAndKruskal);
    }

    private static void testTraversalsAndTopo() {
        Graph g = new Graph(6, true);
        g.addEdge(0, 1, 1);
        g.addEdge(0, 2, 1);
        g.addEdge(1, 3, 1);
        g.addEdge(2, 3, 1);
        g.addEdge(3, 4, 1);
        g.addEdge(4, 5, 1);

        List<Integer> bfs = g.bfs(0);
        assertEquals(6, bfs.size(), "bfs visits all");
        assertEquals(0, bfs.get(0), "bfs starts at src");

        List<Integer> dfs = g.dfs(0);
        assertEquals(6, dfs.size(), "dfs visits all");
        assertEquals(0, dfs.get(0), "dfs starts at src");

        List<Integer> topo = g.topologicalSort();
        assertEquals(6, topo.size(), "topo size");
        assertEquals(0, topo.get(0), "topo first");
        assertEquals(5, topo.get(5), "topo last");

        g.addEdge(5, 1, 1); // introduce cycle
        assertTrue(g.topologicalSort().isEmpty(), "cycle yields empty topo sort");
    }

    private static void testDijkstraAndKruskal() {
        Graph g = new Graph(5, false);
        g.addEdge(0, 1, 4);
        g.addEdge(0, 2, 1);
        g.addEdge(2, 1, 2);
        g.addEdge(1, 3, 1);
        g.addEdge(2, 3, 5);

        long[] dist = g.dijkstra(0);
        assertEquals(0L, dist[0], "dist[0]");
        assertEquals(3L, dist[1], "dist[1]");
        assertEquals(1L, dist[2], "dist[2]");
        assertEquals(4L, dist[3], "dist[3]");
        assertEquals(Graph.INF, dist[4], "dist[4] unreachable");

        assertTrue(g.kruskalMstWeight().isEmpty(), "disconnected graph has no MST");
        g.addEdge(3, 4, 7);
        assertEquals(OptionalLong.of(11), g.kruskalMstWeight(), "MST total weight");
    }
}
