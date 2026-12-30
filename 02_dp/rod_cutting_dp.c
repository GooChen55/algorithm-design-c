// 钢条切割问题 (Rod Cutting) - 动态规划 O(n^2)
// 第4章 动态规划小结经典例题
#include <stdio.h>

#define MAXN 105

int main() {
    // price[i] 表示长度为 i 的钢条价格
    int price[] = {0, 1, 5, 8, 9, 10, 17, 17, 20, 24, 30};
    int n = 8;  // 钢条总长度

    int dp[MAXN] = {0};   // dp[j]：长度为 j 的钢条最大收益
    int cut[MAXN] = {0};  // cut[j]：最优第一刀切下的长度

    for (int j = 1; j <= n; j++) {
        int best = -1;
        for (int i = 1; i <= j; i++) {
            if (price[i] + dp[j - i] > best) {
                best = price[i] + dp[j - i];
                cut[j] = i;
            }
        }
        dp[j] = best;
    }

    printf("长度 %d 的钢条最大收益 = %d\n", n, dp[n]);
    printf("切割方案: ");
    int rem = n;
    while (rem > 0) {
        printf("%d ", cut[rem]);
        rem -= cut[rem];
    }
    printf("\n");
    return 0;
}
