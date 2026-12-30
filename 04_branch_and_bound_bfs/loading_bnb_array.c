// 7.3.1装载问题

#include <stdio.h>
#include <string.h>
#define MAXN 100
#define MAXQ 1000

typedef struct {
  int wt;
  int bound;
  int k;
  int x[MAXN];
} Node;

int n, c;
int w[MAXN];
int bestw;
int bestx[MAXN];

Node q[MAXQ];

void bfs() {
  int head = 0, tail = 0;

  // 计算总合
  int tot = 0;
  for (int i = 1; i <= n; ++i) {
    tot += w[i];
  }

  Node root;
  root.wt = 0;
  root.bound = tot;
  root.k = 0;
  for (int i = 1; i <= n; ++i) root.x[i] = 0;
  q[tail++] = root;

  while (head < tail) {
    // cur.k 表示已经决策完的前 k 件物品

    Node cur = q[head++];
    // 叶子节点无需扩展
    if (cur.k == n) continue;

    int next = cur.k + 1;

    int new_bound = cur.bound - w[next];

    // 左子节点
    int left_wt = cur.wt + w[next];
    if (left_wt <= c) {
      Node left = cur;  // 先把 cur 的所有内容（包括 x[] 清单）完整抄过来
      left.wt = left_wt;
      left.bound = new_bound;
      left.k = next;
      left.x[next] = 1;  // 只把第 next 件标成 1

      if (left_wt > bestw) {
        bestw = left_wt;
        for (int i = 1; i <= n; ++i) bestx[i] = left.x[i];
      }

      if (next < n && left.wt + left.bound > bestw) {
        q[tail++] = left;
      }
    }
    // 右节点
    if (cur.wt + new_bound > bestw) {
      if (next < n) {
        Node right = cur;  // 同样先完整抄过来
        right.bound = new_bound;
        right.k = next;
        right.x[next] = 0;  // 只把第 next 件标成 0
        q[tail++] = right;
      }
    }
  }
}

int main() {
  // 课件演算样例：n = 4, c = 10, W = {6, 7, 4, 2}
  n = 4;
  c = 10;
  w[1] = 6;
  w[2] = 7;
  w[3] = 4;
  w[4] = 2;

  bfs();

  printf("最优装载重量 bestw = %d\n", bestw);
  printf("解向量 X = (");
  for (int i = 1; i <= n; i++) {
    printf("%d%s", bestx[i], i == n ? ")\n" : ", ");
  }

  printf("选中的农产品编号: ");
  for (int i = 1; i <= n; i++) {
    if (bestx[i] == 1) printf("%d ", i);
  }
  printf("\n");

  return 0;
}