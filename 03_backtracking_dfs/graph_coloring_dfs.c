// 图着色问题 (Graph Coloring) - 回溯法 (DFS)
// 期末复习第6章经典例题：用 m 种颜色给无向图顶点着色，使相邻顶点颜色不同
#include <stdio.h>

#define MAXN 20

int n = 4;  // 顶点数
int m = 3;  // 颜色数
int adj[MAXN][MAXN] = {
    {0, 1, 1, 1},
    {1, 0, 1, 0},
    {1, 1, 0, 1},
    {1, 0, 1, 0}
};
int color[MAXN];
int ans_cnt = 0;

// 约束条件：顶点 u 染成 c 色时不能与已染色的相邻顶点冲突
int is_ok(int u, int c) {
    for (int v = 0; v < u; v++) {
        if (adj[u][v] && color[v] == c) return 0;
    }
    return 1;
}

void dfs(int u) {
    if (u == n) {
        ans_cnt++;
        printf("方案 %d: (", ans_cnt);
        for (int i = 0; i < n; i++) {
            printf("%d%s", color[i], i == n - 1 ? ")\n" : ", ");
        }
        return;
    }

    for (int c = 1; c <= m; c++) {
        if (is_ok(u, c)) {
            color[u] = c;
            dfs(u + 1);
            color[u] = 0;
        }
    }
}

int main() {
    printf("%d 顶点 %d 色图着色方案:\n", n, m);
    dfs(0);
    printf("总方案数 = %d\n", ans_cnt);
    return 0;
}
