#include <stdio.h>
#define M 105

typedef struct {
    int x, y;   // x = 列 (0 ~ m-1), y = 行 (0 ~ n-1)
    int step;
} Node;

int n, m;       // n = 总行数, m = 总列数
char g[M][M];   // 按 g[行][列] 存，即 g[y][x]
int vis[M][M];  // 按 vis[行][列] 存，即 vis[y][x]
Node q[M * M];

// 方向数组不动：右、下、左、上（x=列, y=行）
int x[4] = {1, 0, -1, 0};
int y[4] = {0, 1, 0, -1};

// sx, sy, fx, fy 也按 (列, 行) 传参
int bfs(int sx, int sy, int fx, int fy) {
    int tail = 0;
    int head = 0;

    // 1. 起点入队
    q[tail++] = (Node){sx, sy, 0};
    vis[sy][sx] = 1;

    while (head < tail) {
        Node cur = q[head++];
        int cx = cur.x;
        int cy = cur.y;

        // 找到终点
        if (cx == fx && cy == fy) {
            return cur.step;
        }

        for (int i = 0; i < 4; i++) {
            int a = cx + x[i];  // 新列
            int b = cy + y[i];  // 新行

            // a 跟 m(列)比，b 跟 n(行)比
            if (a >= m || a < 0 || b >= n || b < 0) continue;
            // 单引号 '#'，下标是 [b][a]
            if (g[b][a] == '#' || vis[b][a] == 1) continue;

            vis[b][a] = 1;
            q[tail++] = (Node){a, b, cur.step + 1};
        }
    }
    return -1;
}

int main() {
    n = 3; m = 3;
    char sample[3][4] = {
        "..#",
        "#..",
        "#.."
    };
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            g[i][j] = sample[i][j];

    printf("最少步数: %d\n", bfs(0, 0, 2, 2));  // 输出 4
    return 0;
}