//单源最短路

#include <stdio.h>

#define MAXN 20
#define MAXQ 1000
#define INF  1000000000

typedef struct {
    int u;  // 顶点编号（0~7 对应 a~g, t）
    int g;  // 从起点到当前顶点的已走累计代价
} Node;

int n = 8;
const char name[8] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 't'};
int adj[MAXN][MAXN];    // 邻接矩阵：无边为 INF，有边为权值
int dist[MAXN];         // 当前已发现的最短距离
int pre[MAXN];          // 父节点数组，用来倒推最短路径

// 初始化课件中的 8 顶点有向图
void build_graph() {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            adj[i][j] = INF;

    // 0:a  1:b  2:c  3:d  4:e  5:f  6:g  7:t
    adj[0][1] = 1; adj[0][2] = 4; adj[0][3] = 4;                  // a -> b, c, d
    adj[1][2] = 2; adj[1][4] = 9;                                 // b -> c, e
    adj[2][3] = 3; adj[2][4] = 6; adj[2][5] = 3; adj[2][6] = 4;   // c -> d, e, f, g
    adj[3][6] = 7;                                                // d -> g
    adj[4][7] = 1;                                                // e -> t
    adj[5][4] = 2; adj[5][7] = 5;                                 // f -> e, t
    adj[6][5] = 1; adj[6][7] = 3;                                 // g -> f, t
}

// 沿着全局 pre[] 从终点 t 倒推回起点 s 并打印
void print_path(int s, int t) {
    int path[MAXN], len = 0;
    for (int v = t; v != -1; v = pre[v]) {
        path[len++] = v;
    }
    printf("最短路线: ");
    for (int i = len - 1; i >= 0; --i) {
        printf("%c%s", name[path[i]], i == 0 ? "\n" : " -> ");
    }
    printf("最短距离: %d\n", dist[t]);
    (void)s;
}

// ==================== 方法 1：普通队列（FIFO 分支限界法） ====================
void sssp_fifo(int s, int t) {
    Node q[MAXQ];
    int head = 0, tail = 0;
    int valid_cnt = 0, skip_cnt = 0;

    for (int i = 0; i < n; ++i) {
        dist[i] = INF;
        pre[i] = -1;
    }
    dist[s] = 0;
    q[tail++] = (Node){s, 0};

    printf("=== 方法 1：普通队列（FIFO）===\n出队顺序: ");
    while (head < tail) {
        Node cur = q[head++];

        // 剪枝：旧记录已过期，直接跳过
        if (cur.g != dist[cur.u]) {
            skip_cnt++;
            continue;
        }

        valid_cnt++;
        printf("%c(%d) ", name[cur.u], cur.g);

        // 注意：FIFO 在带权图里不能遇到 t 就停，必须跑到队列空！
        for (int v = 0; v < n; ++v) {
            if (adj[cur.u][v] < INF && cur.g + adj[cur.u][v] < dist[v]) {
                dist[v] = cur.g + adj[cur.u][v];
                pre[v] = cur.u;
                q[tail++] = (Node){v, dist[v]};
            }
        }
    }
    printf("\n有效出队: %d 次，跳过旧记录: %d 次\n", valid_cnt, skip_cnt);
    print_path(s, t);
}

// ==================== 方法 2：优先队列（按 g 最小出队） ====================
// 为了代码清晰好懂，这里用数组扫最小值代替手写堆（逻辑完全等价）
Node pq[MAXQ];
int pq_size = 0;

void pq_push(int u, int g) {
    pq[pq_size++] = (Node){u, g};
}

Node pq_pop_min() {
    int best = 0;
    for (int i = 1; i < pq_size; ++i) {
        // g 更小优先；g 相等时按字母序（下标更小）优先，与课件一致
        if (pq[i].g < pq[best].g ||
            (pq[i].g == pq[best].g && pq[i].u < pq[best].u)) {
            best = i;
        }
    }
    Node res = pq[best];
    pq[best] = pq[--pq_size];
    return res;
}

void sssp_priority_g(int s, int t) {
    pq_size = 0;
    int valid_cnt = 0, skip_cnt = 0;

    for (int i = 0; i < n; ++i) {
        dist[i] = INF;
        pre[i] = -1;
    }
    dist[s] = 0;
    pq_push(s, 0);

    printf("\n=== 方法 2：优先队列（按 g 最小）===\n出队顺序: ");
    while (pq_size > 0) {
        Node cur = pq_pop_min();

        // 剪枝：旧记录已过期，直接跳过
        if (cur.g != dist[cur.u]) {
            skip_cnt++;
            continue;
        }

        valid_cnt++;
        printf("%c(%d) ", name[cur.u], cur.g);

        // 非负权 + 按 g 最小出队：t 有效出队即可立刻结束！
        if (cur.u == t) break;

        for (int v = 0; v < n; ++v) {
            if (adj[cur.u][v] < INF && cur.g + adj[cur.u][v] < dist[v]) {
                dist[v] = cur.g + adj[cur.u][v];
                pre[v] = cur.u;
                pq_push(v, dist[v]);
            }
        }
    }
    printf("\n有效出队: %d 次，跳过旧记录: %d 次\n", valid_cnt, skip_cnt);
    print_path(s, t);
}

int main() {
    build_graph();
    sssp_fifo(0, 7);        // 0 = a, 7 = t
    sssp_priority_g(0, 7);
    return 0;
}