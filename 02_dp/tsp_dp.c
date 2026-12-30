// 旅行商问题 (TSP) - 动态规划
#include <stdio.h>

#define N   4
#define INF 1000000000
#define ALL ((1 << N) - 1)   // 全集 {V1, V2, V3, V4} = 1111 = 15

int in_set(int S, int city) {
    return (S & (1 << city)) != 0;
}

int remove_city(int S, int city) {
    return S ^ (1 << city);
}

int main() {
    int d[N][N] = {
        {0, 8, 5, 6},
        {8, 0, 3, 4},
        {5, 3, 0, 2},
        {6, 4, 2, 0}
    };

    int dp[1 << N][N];

    // 1. 初始化
    for (int S = 0; S <= ALL; S++) {
        for (int j = 0; j < N; j++) {
            dp[S][j] = INF;
        }
    }
    dp[1 << 0][0] = 0;

    // 2. 自底向上填表（去掉一位后整数一定变小，所以直接按 S 从小到大遍历）
    for (int S = 1; S <= ALL; S++) {
        if (!in_set(S, 0)) continue;

        for (int j = 1; j < N; j++) {
            if (!in_set(S, j)) continue;

            int prev_S = remove_city(S, j);
            for (int i = 0; i < N; i++) {
                if (!in_set(prev_S, i) || dp[prev_S][i] == INF) continue;

                int cost = dp[prev_S][i] + d[i][j];
                if (cost < dp[S][j]) {
                    dp[S][j] = cost;
                }
            }
        }
    }

    // 3. 返回起点 V1，取最短回路
    int ans = INF;
    for (int j = 1; j < N; j++) {
        int total = dp[ALL][j] + d[j][0];
        if (total < ans) ans = total;
    }

    printf("%d\n", ans);
    return 0;
}
