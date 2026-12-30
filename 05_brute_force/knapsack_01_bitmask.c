// 0-1背包问题 - 二进制蛮力枚举
#include <stdio.h>

int knapsack_bitmask(int V, int W, int* w, int* v, int n) {
  int N = 1 << n;
  for (int i = 0; i < N; ++i) {
    int ww = 0;
    int vv = 0;
    int k = i;
    int j = n - 1;
    while (k != 0) {
      int f = k & 1;
      ww += w[j] * f;
      vv += v[j] * f;
      j--;
      k >>= 1;
      if (ww > W) break;
    }
    if (ww <= W) V = (V > vv) ? V : vv;
  }
  return V;
}

int main() {
  int w[4] = {2, 3, 4, 5};
  int v[4] = {3, 4, 5, 6};
  int res = knapsack_bitmask(0, 8, w, v, 4);
  printf("%d\n", res);
  return 0;
}
