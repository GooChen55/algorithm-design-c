// 装车问题 (父指针倒推法求路径)

#include <stdio.h>

#define MAXN 100
#define MAXQ 10000

typedef struct {
    int wt;     // 已装入车的农产品总重量
    int bound;  // 剩余未决策的农产品总重量（k+1 ~ n 之和）
    int k;      // 当前已决策到第 k 件农产品（0 ~ n）
    int pre;    // 父节点在队列 q[] 中的下标（根节点为 -1）
    int choose; // 当前节点对第 k 件的选择：1 装入，0 不装
} Node;

int n, c;
int w[MAXN];
int bestw = 0;
int best_idx = -1;  // 最优节点在队列 q[] 中的下标
int bestx[MAXN];

Node q[MAXQ];

void bfs_loading() {
    int head = 0, tail = 0;

    // 1. 计算所有物品总重，初始化根节点并入队
    int tot = 0;
    for (int i = 1; i <= n; ++i) tot += w[i];

    q[tail++] = (Node){0, tot, 0, -1, 0};

    // 2. 广度优先扩展（FIFO 分支限界法）
    while (head < tail) {
        int cur_idx = head;       // 记录当前节点在 q[] 中的下标，供儿子节点当 pre
        Node cur = q[head++];

        // 叶子节点无需再扩展
        if (cur.k == n) continue;

        int next = cur.k + 1;
        int new_bound = cur.bound - w[next];

        // ---------- 左子节点：装入第 next 件 (choose = 1) ----------
        int left_wt = cur.wt + w[next];
        if (left_wt <= c) {
            Node left = {left_wt, new_bound, next, cur_idx, 1};

            // 若刷新最优解（哪怕 next == n），也要入队以便记录 best_idx 供倒推
            // 否则只有当还有后续物品且有希望超过 bestw 时才入队
            if (left_wt > bestw || (next < n && left_wt + new_bound > bestw)) {
                int left_idx = tail;
                q[tail++] = left;
                if (left_wt > bestw) {
                    bestw = left_wt;
                    best_idx = left_idx;
                }
            }
        }

        // ---------- 右子节点：不装第 next 件 (choose = 0) ----------
        if (next < n && cur.wt + new_bound > bestw) {
            q[tail++] = (Node){cur.wt, new_bound, next, cur_idx, 0};
        }
    }

    // 3. 根据 best_idx 沿着 pre 一路倒推回根节点，还原解向量 bestx[]
    for (int i = 1; i <= n; ++i) bestx[i] = 0;
    int idx = best_idx;
    while (idx != -1 && q[idx].k > 0) {
        bestx[q[idx].k] = q[idx].choose;
        idx = q[idx].pre;
    }
}

int main() {
    // 课件演算样例：n = 4, c = 10, W = {6, 7, 4, 2}
    n = 4;
    c = 10;
    w[1] = 6;
    w[2] = 7;
    w[3] = 4;
    w[4] = 2;

    bfs_loading();

    printf("最优装载重量 bestw = %d\n", bestw);
    printf("解向量 X = (");
    for (int i = 1; i <= n; ++i) {
        printf("%d%s", bestx[i], i == n ? ")\n" : ", ");
    }

    printf("选中的农产品编号: ");
    for (int i = 1; i <= n; ++i) {
        if (bestx[i] == 1) printf("%d ", i);
    }
    printf("\n");

    return 0;
}