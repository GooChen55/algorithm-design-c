// 部分背包（小数背包）问题 - 贪心算法 O(n log n)
// 期末复习第5章 / 实验指导手册基本题
#include <stdio.h>

#define N 5

typedef struct {
    const char* name;
    double w;
    double p;
    double ratio;
} Item;

void sort_by_ratio(Item items[], int n) {
    for (int i = 0; i < n; i++) items[i].ratio = items[i].p / items[i].w;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (items[j].ratio > items[i].ratio) {
                Item tmp = items[i];
                items[i] = items[j];
                items[j] = tmp;
            }
        }
    }
}

int main() {
    // 沿用课件农产品数据，允许拆分
    Item items[N] = {
        {"茄子",   10, 24, 0},
        {"辣椒",    3,  2, 0},
        {"西红柿",  4,  9, 0},
        {"丝瓜",    5, 10, 0},
        {"黄瓜",    4,  9, 0}
    };
    double W = 13.0;

    sort_by_ratio(items, N);

    double total_val = 0.0;
    double rem = W;
    printf("贪心装入方案:\n");
    for (int i = 0; i < N && rem > 0; i++) {
        if (items[i].w <= rem) {
            total_val += items[i].p;
            rem -= items[i].w;
            printf("  %s: 全部装入 (重 %.1f, 价 %.1f)\n", items[i].name, items[i].w, items[i].p);
        } else {
            double frac = rem / items[i].w;
            total_val += items[i].p * frac;
            printf("  %s: 装入 %.1f%% (重 %.1f, 价 %.2f)\n", items[i].name, frac * 100, rem, items[i].p * frac);
            rem = 0;
        }
    }
    printf("最大总价值 = %.2f\n", total_val);
    return 0;
}
