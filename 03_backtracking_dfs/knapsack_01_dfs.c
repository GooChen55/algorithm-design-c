// 0-1背包问题 - 回溯法 (DFS + 分数背包上界剪枝)
// 课件/期末复习原题：农产品收获季（n=5, W=13）
#include <stdio.h>

#define N 5

typedef struct {
    const char* name;
    int w;
    int p;
    double ratio;  // 单位重量价值 p / w
} Item;

Item items[N + 1];
int W = 13;
int cur_w = 0, cur_p = 0;
int best_p = 0;
int cur_x[N + 1], best_x[N + 1];

// 按单位重量价值降序排序（便于贪心求上界）
void sort_items() {
    for (int i = 1; i <= N; i++) {
        items[i].ratio = (double)items[i].p / items[i].w;
    }
    for (int i = 1; i < N; i++) {
        for (int j = i + 1; j <= N; j++) {
            if (items[j].ratio > items[i].ratio) {
                Item tmp = items[i];
                items[i] = items[j];
                items[j] = tmp;
            }
        }
    }
}

// 限界函数：用分数背包计算从第 k 件开始可能取得的最大价值上界
double bound(int k) {
    int rem = W - cur_w;
    double b = cur_p;
    for (int i = k; i <= N && rem > 0; i++) {
        if (items[i].w <= rem) {
            rem -= items[i].w;
            b += items[i].p;
        } else {
            b += items[i].ratio * rem;
            break;
        }
    }
    return b;
}

void dfs(int k) {
    if (k > N) {
        if (cur_p > best_p) {
            best_p = cur_p;
            for (int i = 1; i <= N; i++) best_x[i] = cur_x[i];
        }
        return;
    }

    // 左子树：选第 k 件（约束条件：不超重）
    if (cur_w + items[k].w <= W) {
        cur_x[k] = 1;
        cur_w += items[k].w;
        cur_p += items[k].p;
        dfs(k + 1);
        cur_w -= items[k].w;
        cur_p -= items[k].p;
    }

    // 右子树：不选第 k 件（限界函数剪枝：上界超过 best_p 才继续）
    if (bound(k + 1) > best_p) {
        cur_x[k] = 0;
        dfs(k + 1);
    }
}

int main() {
    items[1] = (Item){"茄子",   10, 24, 0};
    items[2] = (Item){"辣椒",    3,  2, 0};
    items[3] = (Item){"西红柿",  4,  9, 0};
    items[4] = (Item){"丝瓜",    5, 10, 0};
    items[5] = (Item){"黄瓜",    4,  9, 0};

    sort_items();
    dfs(1);

    printf("最大总价值 = %d\n", best_p);
    printf("最优方案: ");
    for (int i = 1; i <= N; i++) {
        if (best_x[i]) printf("%s(重%d,价%d) ", items[i].name, items[i].w, items[i].p);
    }
    printf("\n");
    return 0;
}
