// 0-1背包问题 - 动态规划 O(nW)
// 课件原题：农产品收获季（n=5, W=13）
#include <stdio.h>

#define N 5
#define W 13

int max(int a, int b) {
    return a > b ? a : b;
}

int main() {
    const char* name[N + 1] = {"", "茄子", "辣椒", "西红柿", "丝瓜", "黄瓜"};
    int weight[N + 1]       = {0, 10, 3, 4, 5, 4};
    int price[N + 1]        = {0, 24, 2, 9, 10, 9};

    int dp[N + 1][W + 1] = {0};

    // 1. 自底向上填表
    for (int i = 1; i <= N; i++) {
        for (int w = 1; w <= W; w++) {
            if (w < weight[i]) {
                dp[i][w] = dp[i - 1][w];
            } else {
                dp[i][w] = max(dp[i - 1][w], dp[i - 1][w - weight[i]] + price[i]);
            }
        }
    }

    printf("最大总价值 = %d\n", dp[N][W]);

    // 2. 追踪表格，还原选择方案
    int chosen[N + 1] = {0};
    int cur_w = W;
    for (int i = N; i >= 1; i--) {
        if (dp[i][cur_w] != dp[i - 1][cur_w]) {
            chosen[i] = 1;
            cur_w -= weight[i];
        }
    }

    printf("最优方案: ");
    for (int i = 1; i <= N; i++) {
        if (chosen[i]) printf("%s(重%d,价%d) ", name[i], weight[i], price[i]);
    }
    printf("\n");
    return 0;
}
