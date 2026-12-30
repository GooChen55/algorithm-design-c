// 0-1背包问题 - 递归蛮力枚举
#include <stdio.h>

int zero_one_bag(int V, int W, int* w, int* v, int n, int cnt, int vv, int ww) {
  if (cnt == n) {
    return vv;
  }

  // 1. 不选第 cnt 件物品
  int not_take = zero_one_bag(V, W, w, v, n, cnt + 1, vv, ww);

  // 2. 选第 cnt 件物品
  int take = 0;
  if (ww + w[cnt] <= W) {
    take = zero_one_bag(V, W, w, v, n, cnt + 1, vv + v[cnt], ww + w[cnt]);
  }

  return (take > not_take) ? take : not_take;
}

int main() {
  int w[4] = {2, 3, 4, 5};
  int v[4] = {3, 4, 5, 6};
  int res = zero_one_bag(0, 8, w, v, 4, 0, 0, 0);
  printf("%d\n", res);
  return 0;
}
