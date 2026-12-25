#include "graph.h"
#include "test_harness.h"

static void test_bfs_dfs_topo(void) {
    Graph g;
    ASSERT_TRUE(graph_init(&g, 6, true));
    ASSERT_TRUE(graph_add_edge(&g, 0, 1, 1));
    ASSERT_TRUE(graph_add_edge(&g, 0, 2, 1));
    ASSERT_TRUE(graph_add_edge(&g, 1, 3, 1));
    ASSERT_TRUE(graph_add_edge(&g, 2, 3, 1));
    ASSERT_TRUE(graph_add_edge(&g, 3, 4, 1));
    ASSERT_TRUE(graph_add_edge(&g, 4, 5, 1));

    size_t order[6];
    ASSERT_EQ_SIZE(6, graph_bfs(&g, 0, order, 6));
    ASSERT_EQ_SIZE(0, order[0]);
    ASSERT_EQ_SIZE(5, order[5]);

    ASSERT_EQ_SIZE(6, graph_dfs(&g, 0, order, 6));
    ASSERT_EQ_SIZE(0, order[0]);

    ASSERT_TRUE(graph_topo_sort(&g, order));
    ASSERT_EQ_SIZE(0, order[0]);
    ASSERT_EQ_SIZE(5, order[5]);

    /* Introduce a cycle -> topo sort must fail */
    ASSERT_TRUE(graph_add_edge(&g, 5, 1, 1));
    ASSERT_FALSE(graph_topo_sort(&g, order));

    graph_free(&g);
}

static void test_dijkstra_and_kruskal(void) {
    Graph g;
    ASSERT_TRUE(graph_init(&g, 5, false));
    ASSERT_TRUE(graph_add_edge(&g, 0, 1, 4));
    ASSERT_TRUE(graph_add_edge(&g, 0, 2, 1));
    ASSERT_TRUE(graph_add_edge(&g, 2, 1, 2));
    ASSERT_TRUE(graph_add_edge(&g, 1, 3, 1));
    ASSERT_TRUE(graph_add_edge(&g, 2, 3, 5));
    /* Vertex 4 disconnected */

    int64_t dist[5];
    ASSERT_TRUE(graph_dijkstra(&g, 0, dist));
    ASSERT_EQ_INT(0, dist[0]);
    ASSERT_EQ_INT(3, dist[1]);
    ASSERT_EQ_INT(1, dist[2]);
    ASSERT_EQ_INT(4, dist[3]);
    ASSERT_EQ_INT(GRAPH_INF, dist[4]);

    int64_t mst = 0;
    ASSERT_FALSE(graph_kruskal_mst(&g, &mst)); /* disconnected */
    ASSERT_TRUE(graph_add_edge(&g, 3, 4, 7));
    ASSERT_TRUE(graph_kruskal_mst(&g, &mst));
    ASSERT_EQ_INT(11, mst); /* 1 + 2 + 1 + 7 */

    graph_free(&g);
}

int main(void) {
    RUN_TEST(test_bfs_dfs_topo);
    RUN_TEST(test_dijkstra_and_kruskal);
    TEST_SUMMARY();
}
