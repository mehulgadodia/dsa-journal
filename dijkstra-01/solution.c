/*
 * Dijkstra's shortest path (standalone problem, not from LeetCode)
 *
 * Given a weighted graph with non-negative edge weights and one source node,
 * find the cheapest total weight of a path from the source to every other
 * node. "Cheapest" is the sum of the edge weights along the path, not the
 * number of edges: the path with fewer hops can easily be the more expensive
 * one, which is why plain BFS and plain greedy do not solve this.
 *
 * The idea. Keep a distance estimate dist[v] for every node, INF until the
 * node has been reached. Start with dist[source] = 0. Then, over and over:
 *
 *   1. pick the not-yet-settled node u with the smallest dist[u]
 *   2. settle it: its distance is now final, nothing can improve it, because
 *      every other route to u would have to leave some unsettled node with an
 *      already-larger distance and then add a non-negative edge on top
 *   3. relax its edges: for every edge u -> v of weight w, if
 *      dist[u] + w < dist[v], then dist[v] = dist[u] + w and parent[v] = u
 *
 * Repeat until every reachable node has been settled. Nodes left at INF are
 * not reachable from the source at all.
 *
 * Why picking the smallest dist first is safe: edge weights are never
 * negative, so a path can only get longer as it goes on. That is the whole
 * reason Dijkstra needs non-negative weights. With one negative edge, the
 * "settled means final" step is a lie, and the answer can come out too large;
 * Bellman-Ford is the algorithm for that case.
 *
 * Time: O(V^2) with this simple "scan for the minimum" selection, which is
 * fine for small graphs and is what this file does. A binary heap brings it
 * down to O((V + E) log V). Space: O(V^2) for the adjacency matrix, O(V) for
 * dist and parent.
 *
 * Where it can go wrong in practice:
 *   - negative edge weights (see above): the answer can be wrong, so check
 *     for them before running instead of trusting the result
 *   - an unreachable node: dist stays INF, and adding an edge weight to INF
 *     overflows if INF is INT_MAX, so the relax step must skip INF nodes
 *   - a 0-weight edge looks exactly like "no edge" in an adjacency matrix
 *     that uses 0 for missing edges; this file uses 0 for "no edge", so a
 *     real 0-weight edge would be lost
 *   - forgetting to mark the source settled, or settling a node twice
 */

#include <assert.h>
#include <limits.h>
#include <stdio.h>

#define MAX_NODES 8
#define INF INT_MAX

/* graph[u][v] is the weight of the edge u -> v, or 0 when there is no edge.
 * The graph is directed here; add both u -> v and v -> u for an undirected
 * graph (the tests below do exactly that). */
typedef int Graph[MAX_NODES][MAX_NODES];

/*
 * Fill dist[0..n-1] with the shortest distance from src to each node, and
 * parent[0..n-1] with the node each one was reached from (the source has -1,
 * unreachable nodes have -1). Unreachable nodes are left at INF.
 */
void dijkstra(int n, const Graph graph, int src, int dist[], int parent[]) {
    int settled[MAX_NODES] = {0};

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }
    if (n <= 0 || src < 0 || src >= n) {
        return;
    }
    dist[src] = 0;

    for (int step = 0; step < n; step++) {
        /* Simple priority selection: the unsettled node with the smallest
         * distance estimate. O(V) per step, so O(V^2) overall. */
        int u = -1;
        for (int v = 0; v < n; v++) {
            if (!settled[v] && dist[v] != INF && (u == -1 || dist[v] < dist[u])) {
                u = v;
            }
        }
        if (u == -1) {
            /* Every node still unsettled is unreachable, so nothing left to
             * relax. This is the only way the loop can end early. */
            break;
        }

        settled[u] = 1;

        for (int v = 0; v < n; v++) {
            if (graph[u][v] <= 0 || settled[v]) {
                continue;
            }
            /* dist[u] is finite here, so the sum cannot overflow. */
            int candidate = dist[u] + graph[u][v];
            if (candidate < dist[v]) {
                dist[v] = candidate;
                parent[v] = u;
            }
        }
    }
}

/* Print "source -> ... -> target", walking parent[] backwards from target.
 * Prints "unreachable" when dist[target] is INF. */
static void print_path(const int dist[], const int parent[], int src, int target) {
    int path[MAX_NODES];
    int len = 0;

    if (dist[target] == INF) {
        printf("  path %d -> %d: unreachable\n", src, target);
        return;
    }
    for (int at = target; at != -1 && len < MAX_NODES; at = parent[at]) {
        path[len++] = at;
    }
    printf("  path %d -> %d (cost %d):", src, target, dist[target]);
    for (int i = len - 1; i >= 0; i--) {
        printf(" %d", path[i]);
        if (i > 0) {
            printf(" ->");
        }
    }
    printf("\n");
}

static void check_dist(const char *name, int got, int want) {
    if (want == INF) {
        printf("%-46s -> %s\n", name, got == INF ? "INF" : "finite (!)");
    } else {
        printf("%-46s -> %d\n", name, got);
    }
    assert(got == want);
}

static void add_undirected(Graph graph, int u, int v, int weight) {
    graph[u][v] = weight;
    graph[v][u] = weight;
}

int main(void) {
    /* 1. Small weighted graph with known answers (the CLRS 5-node graph).
     *    0-1:10  0-3:5  1-2:1  1-3:2  2-4:4  3-1:3  3-2:9  3-4:2  4-0:7  4-2:6
     *    Shortest from 0: 0 -> 3 costs 5, then 3 -> 1 costs 3 (so 8, not the
     *    direct 10), 3 -> 4 costs 2 (so 7), and 1 -> 2 costs 1 (so 9). Node 2
     *    is first reached the long way, 0 -> 3 -> 2 = 14, and relaxed down to
     *    9 later when node 1 is settled, which is why the distances cannot be
     *    read off in the order the nodes are settled. */
    {
        Graph g = {{0}};
        g[0][1] = 10; g[0][3] = 5;
        g[1][2] = 1;  g[1][3] = 2;
        g[2][4] = 4;
        g[3][1] = 3;  g[3][2] = 9; g[3][4] = 2;
        g[4][0] = 7;  g[4][2] = 6;

        int dist[MAX_NODES], parent[MAX_NODES];
        dijkstra(5, g, 0, dist, parent);

        puts("1. small weighted graph, source 0");
        check_dist("dist to 0", dist[0], 0);
        check_dist("dist to 1", dist[1], 8);
        check_dist("dist to 2", dist[2], 9);
        check_dist("dist to 3", dist[3], 5);
        check_dist("dist to 4", dist[4], 7);
        assert(parent[0] == -1);
        assert(parent[1] == 3);
        assert(parent[2] == 1);
        assert(parent[3] == 0);
        print_path(dist, parent, 0, 4);
        assert(parent[4] == 3);
    }

    /* 2. A disconnected graph: nodes 0-1-2 are one piece, 3-4 are another,
     *    and 5 is alone. From 0 the far piece and the lone node stay INF. */
    {
        Graph g = {{0}};
        add_undirected(g, 0, 1, 2);
        add_undirected(g, 1, 2, 3);
        add_undirected(g, 3, 4, 1);

        int dist[MAX_NODES], parent[MAX_NODES];
        dijkstra(6, g, 0, dist, parent);

        puts("2. disconnected graph, source 0");
        check_dist("dist to 2", dist[2], 5);
        check_dist("dist to 3 (other piece)", dist[3], INF);
        check_dist("dist to 4 (other piece)", dist[4], INF);
        check_dist("dist to 5 (isolated)", dist[5], INF);
        assert(parent[3] == -1 && parent[5] == -1);
        print_path(dist, parent, 0, 4);
    }

    /* 3. Greedy is not enough. The direct edge 0 -> 3 costs 10; three cheap
     *    hops 0 -> 1 -> 2 -> 3 cost 1 + 1 + 1 = 3. An algorithm that always
     *    takes the cheapest edge leaving the current node grabs 0 -> 3 and
     *    answers 10. Dijkstra relaxes every edge of a settled node and
     *    compares the totals, so it keeps the 3. Same idea for 0 -> 4 below:
     *    the direct 20 loses to 0 -> 1 -> 2 -> 3 -> 4 = 4. */
    {
        Graph g = {{0}};
        g[0][3] = 10;
        g[0][1] = 1;
        g[1][2] = 1;
        g[2][3] = 1;
        g[3][4] = 1;
        g[0][4] = 20;

        int dist[MAX_NODES], parent[MAX_NODES];
        dijkstra(5, g, 0, dist, parent);

        puts("3. greedy path is not the shortest, source 0");
        check_dist("dist to 3 (direct 10 vs 3 hops of 1)", dist[3], 3);
        check_dist("dist to 4 (direct 20 vs 4 hops of 1)", dist[4], 4);
        assert(parent[3] == 2);
        assert(parent[4] == 3);
        print_path(dist, parent, 0, 4);
    }

    /* 4. Source in the middle of a chain, and a source whose edges all point
     *    at it: distances are measured from the source only. */
    {
        Graph g = {{0}};
        add_undirected(g, 0, 1, 4);
        add_undirected(g, 1, 2, 6);

        int dist[MAX_NODES], parent[MAX_NODES];
        dijkstra(3, g, 1, dist, parent);

        puts("4. source is node 1, middle of a chain");
        check_dist("dist to 1 (source)", dist[1], 0);
        check_dist("dist to 0", dist[0], 4);
        check_dist("dist to 2", dist[2], 6);
        assert(parent[1] == -1);
        print_path(dist, parent, 1, 2);
    }

    puts("ok");
    return 0;
}
