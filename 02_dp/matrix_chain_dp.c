// 矩阵连乘问题 - 区间动态规划 O(n^3)
// 实验指导手册原题：n=6, p={30, 35, 15, 5, 10, 20, 25}
#include <stdio.h>

#define N   6
#define INF 1000000000000LL

long long m[N + 1][N + 1];  // m[i][j]: Ai..Aj 最少乘法次数
int s[N + 1][N + 1];        // s[i][j]: 最优断开位置 k

void print_order(int i, int j) {
    if (i == j) {
        printf("A%d", i);
        return;
    }
    printf("(");
    print_order(i, s[i][j]);
    print_order(s[i][j] + 1, j);
    printf(")");
}

int main() {
    int p[N + 1] = {30, 35, 15, 5, 10, 20, 25};

    // 1. 按链长 r = 2..N 斜着填表
    for (int r = 2; r <= N; r++) {
        for (int i = 1; i <= N - r + 1; i++) {
            int j = i + r - 1;
            m[i][j] = INF;
            for (int k = i; k < j; k++) {
                long long cost = m[i][k] + m[k + 1][j] + (long long)p[i - 1] * p[k] * p[j];
                if (cost < m[i][j]) {
                    m[i][j] = cost;
                    s[i][j] = k;
                }
            }
        }
    }

    printf("最少标量乘法次数 = %lld\n", m[1][N]);
    printf("最优加括号方案: ");
    print_order(1, N);
    printf("\n");
    return 0;
}
