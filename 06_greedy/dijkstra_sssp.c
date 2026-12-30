// 单源最短路径 - Dijkstra 算法（贪心法，要求边权非负） O(V^2)
#include <stdio.h>

#define V   5
#define INF 1000000000

int main() {
    int g[V][V] = {
        {0, 10, INF, 30, 100},
        {INF, 0, 50, INF, INF},
        {INF, INF, 0, INF, 10},
        {INF, INF, 20, 0, 60},
        {INF, INF, INF, INF, 0}
    };

    int dist[V], vis[V] = {0}, pre[V];
    int s = 0;

    for (int i = 0; i < V; i++) {
        dist[i] = g[s][i];
        pre[i] = (g[s][i] < INF && i != s) ? s : -1;
    }
    dist[s] = 0;
    vis[s] = 1;

    for (int step = 1; step < V; step++) {
        int u = -1, min_d = INF;
        for (int i = 0; i < V; i++) {
            if (!vis[i] && dist[i] < min_d) {
                min_d = dist[i];
                u = i;
            }
        }
        if (u == -1) break;
        vis[u] = 1;

        for (int v = 0; v < V; v++) {
            if (!vis[v] && g[u][v] < INF && dist[u] + g[u][v] < dist[v]) {
                dist[v] = dist[u] + g[u][v];
                pre[v] = u;
            }
        }
    }

    printf("从源点 0 出发的最短距离:\n");
    for (int i = 0; i < V; i++) {
        printf("  0 -> %d : %d\n", i, dist[i]);
    }
    return 0;
}
