// 指数型枚举 (子集枚举) - DFS 回溯
#include <stdio.h>

void subset_enum(int n, int cnt, int* st) {
  if (cnt > n) {
    for (int i = 1; i <= n; ++i) {
      if (st[i] == 1) printf("%d ", i);
    }
    printf("\n");
    return;
  }

  // 不选
  st[cnt] = 0;
  subset_enum(n, cnt + 1, st);

  // 选
  st[cnt] = 1;
  subset_enum(n, cnt + 1, st);
}

int main() {
  int n;
  printf("请输入n: ");
  scanf("%d", &n);
  int st[n + 1];  // 0: not chose; 1: chose
  for (int i = 0; i <= n; ++i) st[i] = 0;
  subset_enum(n, 1, st);
  return 0;
}
