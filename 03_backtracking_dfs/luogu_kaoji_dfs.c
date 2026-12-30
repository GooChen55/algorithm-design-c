#include <stdio.h>
int tot = 0;
void dfs(int cnt, int* a, int rem, int print) {
  if (cnt == 10) {
    if (rem == 0) {
      if (print == 1) {
        for (int i = 0; i < 10; i++) printf("%d ", a[i]);
        printf("\n");
      }
      else {
        tot ++;
      }
    }
    return;
  }

  for (int i = 0; i <= 2 && i <= rem; ++i) {
    a[cnt] += i;
    dfs(cnt + 1, a, rem - i, print);
    a[cnt] -= i;
  }
}

int main() {
  int n;
  printf("请输入n: ");
  scanf("%d", &n);
  n -= 10;
  if (n < 0 || n > 20) return 0;
  int a[10];
  for (int i = 0; i < 10; i++) a[i] = 1;
  int print = 0;
  dfs(0, a, n, 0);
  printf("总方案数 : %d\n", tot);
  dfs(0, a, n, 1);
}