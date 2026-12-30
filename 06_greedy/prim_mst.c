// 最小生成树 - Prim 算法（贪心法，适合稠密图） O(V^2)
#include <stdio.h>

#define V   6
#define INF 1000000000

int main() {
    int g[V][V] = {
        {0, 6, 1, 5, INF, INF},
        {6, 0, 5, INF, 3, INF},
        {1, 5, 0, 5, 6, 4},
        {5, INF, 5, 0, INF, 2},
        {INF, 3, 6, INF, 0, 6},
        {INF, INF, 4, 2, 6, 0}
    };

    int lowcost[V];   // 各点到当前生成树的最小边权
    int closest[V];   // 对应的树内节点
    int in_mst[V] = {0};

    in_mst[0] = 1;
    for (int i = 1; i < V; i++) {
        lowcost[i] = g[0][i];
        closest[i] = 0;
    }

    int total = 0;
    printf("Prim 选边过程:\n");
    for (int step = 1; step < V; step++) {
        int u = -1, min_w = INF;
        for (int i = 0; i < V; i++) {
            if (!in_mst[i] && lowcost[i] < min_w) {
                min_w = lowcost[i];
                u = i;
            }
        }
        in_mst[u] = 1;
        total += min_w;
        printf("  (%d, %d) 权值=%d\n", closest[u], u, min_w);

        for (int i = 0; i < V; i++) {
            if (!in_mst[i] && g[u][i] < lowcost[i]) {
                lowcost[i] = g[u][i];
                closest[i] = u;
            }
        }
    }
    printf("最小生成树总权值 = %d\n", total);
    return 0;
}
