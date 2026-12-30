// 装载问题 - 回溯法 (DFS + 上界剪枝)
// 实验指导手册回溯法基本题：判断是否能将集装箱装上载重为 c1、c2 的两艘轮船
#include <stdio.h>

#define MAXN 20

int n = 3;
int c1 = 50, c2 = 50;
int w[MAXN] = {0, 10, 40, 40};
int cur_w = 0, best_w = 0;
int rem_w = 0;
int x[MAXN], best_x[MAXN];

void dfs(int k) {
    if (k > n) {
        if (cur_w > best_w) {
            best_w = cur_w;
            for (int i = 1; i <= n; i++) best_x[i] = x[i];
        }
        return;
    }

    rem_w -= w[k];

    // 左子树：装入第一艘船（约束条件）
    if (cur_w + w[k] <= c1) {
        x[k] = 1;
        cur_w += w[k];
        dfs(k + 1);
        cur_w -= w[k];
    }

    // 右子树：不装第一艘船（限界剪枝）
    if (cur_w + rem_w > best_w) {
        x[k] = 0;
        dfs(k + 1);
    }

    rem_w += w[k];
}

int main() {
    int total = 0;
    for (int i = 1; i <= n; i++) total += w[i];
    rem_w = total;

    dfs(1);

    printf("第一艘船最大装载重量 = %d\n", best_w);
    if (total - best_w <= c2) {
        printf("可行！两艘船可以全部装下。\n第一艘船装载: ");
        for (int i = 1; i <= n; i++) if (best_x[i]) printf("%d(重%d) ", i, w[i]);
        printf("\n第二艘船装载: ");
        for (int i = 1; i <= n; i++) if (!best_x[i]) printf("%d(重%d) ", i, w[i]);
        printf("\n");
    } else {
        printf("无可行方案！\n");
    }
    return 0;
}
