// 旅行商问题 (TSP) - 优先队列分支限界法
// 期末复习第7章经典例题：沿用课件 4 城市原题距离矩阵
#include <stdio.h>

#define N    4
#define INF  1000000000
#define MAXQ 1000

int d[N][N] = {
    {0, 8, 5, 6},
    {8, 0, 3, 4},
    {5, 3, 0, 2},
    {6, 4, 2, 0}
};

typedef struct {
    int path[N];  // 已访问城市序列
    int len;      // 当前已访问城市数
    int cost;     // 已走路径总长
    int lb;       // 下界：已走代价 + 尚未访问城市的最小出边之和
} Node;

Node pq[MAXQ];
int pq_size = 0;

int calc_lb(const Node* nd) {
    int in_path[N] = {0};
    for (int i = 0; i < nd->len; i++) in_path[nd->path[i]] = 1;

    int lb = nd->cost;
    int last = nd->path[nd->len - 1];

    // 当前末节点最小出边
    int m = INF;
    for (int j = 0; j < N; j++) {
        if ((!in_path[j] || (nd->len == N && j == 0)) && j != last && d[last][j] < m) {
            m = d[last][j];
        }
    }
    if (m < INF) lb += m;

    // 其余未访问节点的最小出边
    for (int i = 0; i < N; i++) {
        if (in_path[i]) continue;
        int mi = INF;
        for (int j = 0; j < N; j++) {
            if (i != j && (!in_path[j] || j == 0) && d[i][j] < mi) {
                mi = d[i][j];
            }
        }
        if (mi < INF) lb += mi;
    }
    return lb;
}

void pq_push(Node nd) {
    pq[pq_size++] = nd;
}

Node pq_pop_min() {
    int best = 0;
    for (int i = 1; i < pq_size; i++) {
        if (pq[i].lb < pq[best].lb) best = i;
    }
    Node res = pq[best];
    pq[best] = pq[--pq_size];
    return res;
}

int main() {
    int best_cost = INF;
    int best_path[N + 1] = {0};

    Node root = {{0}, 1, 0, 0};
    root.lb = calc_lb(&root);
    pq_push(root);

    while (pq_size > 0) {
        Node cur = pq_pop_min();
        if (cur.lb >= best_cost) continue;  // 下界剪枝

        if (cur.len == N) {
            int total = cur.cost + d[cur.path[N - 1]][0];
            if (total < best_cost) {
                best_cost = total;
                for (int i = 0; i < N; i++) best_path[i] = cur.path[i];
                best_path[N] = 0;
            }
            continue;
        }

        int in_path[N] = {0};
        for (int i = 0; i < cur.len; i++) in_path[cur.path[i]] = 1;

        for (int nxt = 1; nxt < N; nxt++) {
            if (in_path[nxt]) continue;
            Node child = cur;
            child.path[child.len++] = nxt;
            child.cost += d[cur.path[cur.len - 1]][nxt];
            child.lb = calc_lb(&child);
            if (child.lb < best_cost) pq_push(child);
        }
    }

    printf("最短回路长度 = %d\n", best_cost);
    printf("最优回路: ");
    for (int i = 0; i <= N; i++) {
        printf("V%d%s", best_path[i] + 1, i == N ? "\n" : " -> ");
    }
    return 0;
}
