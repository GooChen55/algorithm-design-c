// 图像压缩问题 - 动态规划 O(n * Lmax)
// 实验指导手册第3章提高题：求像素序列的最优分段，每段长度不超过 256，段头开销 11 位
#include <stdio.h>

#define MAXN 105
#define LMAX 256
#define HEADER 11

// 计算存储像素值 p 所需的二进制位数
int length_bits(int p) {
    int k = 1;
    p /= 2;
    while (p > 0) {
        k++;
        p /= 2;
    }
    return k;
}

int main() {
    int p[] = {0, 10, 12, 15, 255, 1, 2};  // 下标从 1 开始
    int n = 6;

    int s[MAXN] = {0};  // s[i]：前 i 个像素的最小存储位数
    int l[MAXN] = {0};  // l[i]：最后一段的长度
    int b[MAXN] = {0};  // b[i]：最后一段每个像素的存储位数

    for (int i = 1; i <= n; i++) {
        int bmax = length_bits(p[i]);
        s[i] = s[i - 1] + bmax + HEADER;
        l[i] = 1;
        b[i] = bmax;

        for (int j = 2; j <= i && j <= LMAX; j++) {
            int bj = length_bits(p[i - j + 1]);
            if (bj > bmax) bmax = bj;
            int cand = s[i - j] + j * bmax + HEADER;
            if (cand < s[i]) {
                s[i] = cand;
                l[i] = j;
                b[i] = bmax;
            }
        }
    }

    printf("最少总存储位数 = %d\n", s[n]);

    // 倒推分段方案
    int seg_l[MAXN], seg_b[MAXN], seg_cnt = 0;
    int idx = n;
    while (idx > 0) {
        seg_l[seg_cnt] = l[idx];
        seg_b[seg_cnt] = b[idx];
        seg_cnt++;
        idx -= l[idx];
    }

    printf("最优分段 (共 %d 段):\n", seg_cnt);
    for (int k = seg_cnt - 1; k >= 0; k--) {
        printf("  长度 %d, 每像素 %d bit\n", seg_l[k], seg_b[k]);
    }
    return 0;
}
