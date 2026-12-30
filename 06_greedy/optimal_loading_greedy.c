// 最优装载问题 - 贪心算法 O(n log n)
// 策略：优先装最轻的集装箱，使装上船的集装箱数量最多
#include <stdio.h>

void sort_asc(int w[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (w[j] < w[i]) {
                int t = w[i]; w[i] = w[j]; w[j] = t;
            }
        }
    }
}

int main() {
    int w[] = {50, 20, 30, 10, 40, 25};
    int n = sizeof(w) / sizeof(w[0]);
    int c = 100;

    sort_asc(w, n);

    int used = 0, cnt = 0;
    printf("装入的集装箱重量: ");
    for (int i = 0; i < n; i++) {
        if (used + w[i] <= c) {
            used += w[i];
            cnt++;
            printf("%d ", w[i]);
        } else {
            break;
        }
    }
    printf("\n最多装载箱数 = %d，总重量 = %d / %d\n", cnt, used, c);
    return 0;
}
