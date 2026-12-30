// 全排列 - DFS 回溯
#include <stdio.h>

// cnt 为第几层（哪一个位置）
void permutation(int n, int cnt, int* a, int* st) {
  if (cnt > n) {
    for (int i = 1; i <= n; i++) {
      printf("%d ", a[i]);
    }
    printf("\n");
    return;
  }

  // 枚举数字
  for (int i = 1; i <= n; i++) {
    if (st[i] == 1) continue;

    // 选择
    a[cnt] = i;
    st[i] = 1;

    // 递归
    permutation(n, cnt + 1, a, st);

    // 撤销选择（回溯）
    st[i] = 0;
  }
}

int main() {
  int n;
  printf("请输入n: ");
  scanf("%d", &n);
  int a[n + 1];
  int st[n + 1];  // 0: not chose; 1: chose
  for (int i = 0; i <= n; ++i) st[i] = 0;
  permutation(n, 1, a, st);
  return 0;
}
