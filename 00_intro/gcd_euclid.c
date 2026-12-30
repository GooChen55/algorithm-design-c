// 最大公约数 - 欧几里得算法（辗转相除法） O(log min(a, b))
// 第1章 绪论经典例题
#include <stdio.h>

int gcd(int a, int b) {
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

int main() {
    int a = 48, b = 18;
    printf("gcd(%d, %d) = %d\n", a, b, gcd(a, b));
    return 0;
}
