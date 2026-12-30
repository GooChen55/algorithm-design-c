// 正整数划分问题 - 递归与分治
// 实验指导手册第2章提高题：求正整数 n 的不同划分个数
#include <stdio.h>

// q(n, m)：将正整数 n 划分为最大加数不超过 m 的划分数
int q(int n, int m) {
    if (n < 1 || m < 1) return 0;
    if (n == 1 || m == 1) return 1;
    if (n < m) return q(n, n);
    if (n == m) return 1 + q(n, n - 1);
    return q(n, m - 1) + q(n - m, m);
}

int main() {
    int n = 6;
    printf("正整数 %d 的不同划分个数 = %d\n", n, q(n, n));
    return 0;
}
