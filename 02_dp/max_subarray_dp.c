// 最大子段和（最大子数组） - 动态规划 O(n)
// 课件原题：求连续子数组的最大和，并用 rec 数组追踪起止位置
#include <stdio.h>

#define MAXN 105

int main() {
    int a[] = {-2, 6, -9, 10, -2, 9, -5};
    int n = sizeof(a) / sizeof(a[0]);

    int b[MAXN];    // b[i] 表示以 a[i] 结尾的最大连续子数组和
    int rec[MAXN];  // rec[i]=1 表示接上前面，rec[i]=0 表示从 i 重新开始

    b[0] = a[0];
    rec[0] = 0;
    int best = b[0];
    int best_end = 0;

    for (int i = 1; i < n; i++) {
        if (b[i - 1] > 0) {
            b[i] = b[i - 1] + a[i];
            rec[i] = 1;
        } else {
            b[i] = a[i];
            rec[i] = 0;
        }
        if (b[i] > best) {
            best = b[i];
            best_end = i;
        }
    }

    // 根据 rec 倒推起点
    int best_start = best_end;
    while (best_start > 0 && rec[best_start] == 1) {
        best_start--;
    }

    printf("最大子段和 = %d\n", best);
    printf("对应区间 [%d..%d]: ", best_start, best_end);
    for (int i = best_start; i <= best_end; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
    return 0;
}
