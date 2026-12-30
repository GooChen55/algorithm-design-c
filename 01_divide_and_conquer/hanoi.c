// 汉诺塔问题 (Hanoi) - 递归与分治 O(2^n)
#include <stdio.h>

int steps = 0;

// 将 n 个盘子从 a 借助 b 移动到 c
void hanoi(int n, char a, char b, char c) {
    if (n == 1) {
        printf("第 %d 步: %c -> %c\n", ++steps, a, c);
        return;
    }
    hanoi(n - 1, a, c, b);
    printf("第 %d 步: %c -> %c\n", ++steps, a, c);
    hanoi(n - 1, b, a, c);
}

int main() {
    int n = 3;
    printf("移动 %d 层汉诺塔:\n", n);
    hanoi(n, 'A', 'B', 'C');
    printf("总步数 = %d\n", steps);
    return 0;
}
