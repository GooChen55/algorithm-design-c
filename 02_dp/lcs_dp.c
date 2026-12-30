// 最长公共子序列 (LCS) - 动态规划 O(mn)
// 课件/实验手册原题：给定两个序列 X 和 Y，求 LCS 长度并还原序列
#include <stdio.h>
#include <string.h>

#define MAXN 105

int dp[MAXN][MAXN];
int dir[MAXN][MAXN];  // 1: 左上(匹配), 2: 上, 3: 左

void print_lcs(const char* x, int i, int j) {
    if (i == 0 || j == 0) return;
    if (dir[i][j] == 1) {
        print_lcs(x, i - 1, j - 1);
        putchar(x[i - 1]);
    } else if (dir[i][j] == 2) {
        print_lcs(x, i - 1, j);
    } else {
        print_lcs(x, i, j - 1);
    }
}

int main() {
    // 课件原例
    const char* x = "ABCBDAB";
    const char* y = "BDCABA";
    int m = (int)strlen(x);
    int n = (int)strlen(y);

    // 1. 自底向上填表
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (x[i - 1] == y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
                dir[i][j] = 1;  // ↖
            } else if (dp[i - 1][j] >= dp[i][j - 1]) {
                dp[i][j] = dp[i - 1][j];
                dir[i][j] = 2;  // ↑
            } else {
                dp[i][j] = dp[i][j - 1];
                dir[i][j] = 3;  // ←
            }
        }
    }

    printf("X = %s\nY = %s\n", x, y);
    printf("LCS 长度 = %d\n", dp[m][n]);
    printf("LCS 内容 = ");
    print_lcs(x, m, n);
    printf("\n");
    return 0;
}
