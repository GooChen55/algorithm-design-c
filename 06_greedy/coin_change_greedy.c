// 硬币找零问题 - 贪心算法（适用于规范面额系统，如人民币）
#include <stdio.h>

int main() {
    int coins[] = {100, 50, 20, 10, 5, 2, 1};
    int m = sizeof(coins) / sizeof(coins[0]);
    int amount = 186;
    int rem = amount;
    int total_cnt = 0;

    printf("找零 %d 元的贪心方案:\n", amount);
    for (int i = 0; i < m; i++) {
        int cnt = rem / coins[i];
        if (cnt > 0) {
            printf("  %3d 元 x %d\n", coins[i], cnt);
            rem %= coins[i];
            total_cnt += cnt;
        }
    }
    printf("最少硬币/纸币张数 = %d\n", total_cnt);
    return 0;
}
