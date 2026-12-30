// 0-1背包问题 - 优先队列分支限界法 (用分数背包作上界)
// 期末复习第7章经典例题：农产品收获季（n=5, W=13）
#include <stdio.h>

#define N    5
#define MAXQ 1000

typedef struct {
    const char* name;
    int w;
    int p;
    double ratio;
} Item;

typedef struct {
    int k;       // 已决策完前 k 件
    int wt;      // 当前总重
    int val;     // 当前总价
    double ub;   // 上界（分数背包估值）
    int x[N + 1];
} Node;

Item items[N + 1];
int W = 13;

Node pq[MAXQ];
int pq_size = 0;

void sort_items() {
    for (int i = 1; i <= N; i++) {
        items[i].ratio = (double)items[i].p / items[i].w;
    }
    for (int i = 1; i < N; i++) {
        for (int j = i + 1; j <= N; j++) {
            if (items[j].ratio > items[i].ratio) {
                Item tmp = items[i];
                items[i] = items[j];
                items[j] = tmp;
            }
        }
    }
}

double calc_ub(int k, int wt, int val) {
    int rem = W - wt;
    double ub = val;
    for (int i = k + 1; i <= N && rem > 0; i++) {
        if (items[i].w <= rem) {
            rem -= items[i].w;
            ub += items[i].p;
        } else {
            ub += items[i].ratio * rem;
            break;
        }
    }
    return ub;
}

void pq_push(Node nd) {
    pq[pq_size++] = nd;
}

Node pq_pop_max() {
    int best = 0;
    for (int i = 1; i < pq_size; i++) {
        if (pq[i].ub > pq[best].ub) best = i;
    }
    Node res = pq[best];
    pq[best] = pq[--pq_size];
    return res;
}

int main() {
    items[1] = (Item){"茄子",   10, 24, 0};
    items[2] = (Item){"辣椒",    3,  2, 0};
    items[3] = (Item){"西红柿",  4,  9, 0};
    items[4] = (Item){"丝瓜",    5, 10, 0};
    items[5] = (Item){"黄瓜",    4,  9, 0};

    sort_items();

    int best_val = 0;
    int best_x[N + 1] = {0};

    Node root = {0, 0, 0, calc_ub(0, 0, 0), {0}};
    pq_push(root);

    while (pq_size > 0) {
        Node cur = pq_pop_max();
        if (cur.ub <= best_val) continue;  // 剪枝：上界不如当前最优
        if (cur.k == N) continue;

        int next = cur.k + 1;

        // 左孩子：选第 next 件
        if (cur.wt + items[next].w <= W) {
            Node left = cur;
            left.k = next;
            left.wt += items[next].w;
            left.val += items[next].p;
            left.x[next] = 1;
            left.ub = calc_ub(next, left.wt, left.val);

            if (left.val > best_val) {
                best_val = left.val;
                for (int i = 1; i <= N; i++) best_x[i] = left.x[i];
            }
            if (next < N && left.ub > best_val) pq_push(left);
        }

        // 右孩子：不选第 next 件
        double right_ub = calc_ub(next, cur.wt, cur.val);
        if (next < N && right_ub > best_val) {
            Node right = cur;
            right.k = next;
            right.x[next] = 0;
            right.ub = right_ub;
            pq_push(right);
        }
    }

    printf("最大总价值 = %d\n", best_val);
    printf("最优方案: ");
    for (int i = 1; i <= N; i++) {
        if (best_x[i]) printf("%s(重%d,价%d) ", items[i].name, items[i].w, items[i].p);
    }
    printf("\n");
    return 0;
}
