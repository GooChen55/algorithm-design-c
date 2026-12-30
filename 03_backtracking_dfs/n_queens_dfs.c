// N 皇后问题 - 回溯法 (DFS)
// 实验指导手册基本题 / 期末复习经典例题
#include <stdio.h>
#include <stdlib.h>

#define MAXN 20

int n = 4;
int col[MAXN];   // col[row] = 该行皇后所在列
int ans_cnt = 0;

// 约束函数：判断是否与前 row-1 行的皇后同列或同斜线
int is_safe(int row, int c) {
    for (int i = 1; i < row; i++) {
        if (col[i] == c || abs(col[i] - c) == abs(i - row)) {
            return 0;
        }
    }
    return 1;
}

void dfs(int row) {
    if (row > n) {
        ans_cnt++;
        printf("解 %d: (", ans_cnt);
        for (int i = 1; i <= n; i++) {
            printf("%d%s", col[i], i == n ? ")\n" : ", ");
        }
        return;
    }

    for (int c = 1; c <= n; c++) {
        if (is_safe(row, c)) {
            col[row] = c;
            dfs(row + 1);
        }
    }
}

int main() {
    printf("%d 皇后问题所有解:\n", n);
    dfs(1);
    printf("总解数 = %d\n", ans_cnt);
    return 0;
}
