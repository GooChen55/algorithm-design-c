// 最小生成树 - Kruskal 算法（贪心法 + 并查集，适合稀疏图） O(E log E)
#include <stdio.h>

#define V 6

typedef struct {
    int u, v, w;
} Edge;

int parent[V];

int find(int x) {
    if (parent[x] != x) parent[x] = find(parent[x]);
    return parent[x];
}

void sort_edges(Edge e[], int m) {
    for (int i = 0; i < m - 1; i++) {
        for (int j = i + 1; j < m; j++) {
            if (e[j].w < e[i].w) {
                Edge tmp = e[i];
                e[i] = e[j];
                e[j] = tmp;
            }
        }
    }
}

int main() {
    Edge edges[] = {
        {0, 1, 6}, {0, 2, 1}, {0, 3, 5}, {1, 2, 5}, {1, 4, 3},
        {2, 3, 5}, {2, 4, 6}, {2, 5, 4}, {3, 5, 2}, {4, 5, 6}
    };
    int m = sizeof(edges) / sizeof(edges[0]);

    for (int i = 0; i < V; i++) parent[i] = i;
    sort_edges(edges, m);

    int total = 0, used = 0;
    printf("Kruskal 选边过程:\n");
    for (int i = 0; i < m && used < V - 1; i++) {
        int ru = find(edges[i].u);
        int rv = find(edges[i].v);
        if (ru != rv) {
            parent[ru] = rv;
            total += edges[i].w;
            used++;
            printf("  (%d, %d) 权值=%d\n", edges[i].u, edges[i].v, edges[i].w);
        }
    }
    printf("最小生成树总权值 = %d\n", total);
    return 0;
}
