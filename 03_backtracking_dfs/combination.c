// 组合枚举 - DFS 回溯剪枝
#include <stdio.h>

void combine(int* a, int n, int m, int start, int cnt) {
  if (cnt == m) {
    for (int i = 0; i < m; ++i) {
      printf("%d ", a[i]);
    }
    printf("\n");
    return;
  }

  for (int i = start; i <= n; ++i) {
    if (n - i + cnt + 1 < m) break;
    a[cnt] = i;
    combine(a, n, m, i + 1, cnt + 1);
  }
}

int main() {
  int n, m;
  printf("请输入n: ");
  scanf("%d", &n);
  printf("请输入m: ");
  scanf("%d", &m);
  int a[n + 1];
  combine(a, n, m, 1, 0);
  return 0;
}
