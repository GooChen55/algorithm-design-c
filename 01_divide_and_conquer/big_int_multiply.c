// 大整数乘法 - Karatsuba 分治法 (时间复杂度 O(n^log2(3)) ≈ O(n^1.585))
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 去掉前导零（至少保留一位 '0'）
static char* trim_zeros(const char* s) {
    while (*s == '0' && *(s + 1) != '\0') s++;
    char* res = (char*)malloc(strlen(s) + 1);
    strcpy(res, s);
    return res;
}

// 比较两个无前导零的非负整数字符串：a >= b 返回 >= 0
static int cmp_str(const char* a, const char* b) {
    int la = (int)strlen(a), lb = (int)strlen(b);
    if (la != lb) return la - lb;
    return strcmp(a, b);
}

// 大整数加法（非负）：a + b
static char* add_str(const char* a, const char* b) {
    int la = (int)strlen(a), lb = (int)strlen(b);
    int max_len = (la > lb ? la : lb) + 1;
    char* res = (char*)malloc(max_len + 1);
    res[max_len] = '\0';

    int i = la - 1, j = lb - 1, k = max_len - 1, carry = 0;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        res[k--] = (char)('0' + sum % 10);
        carry = sum / 10;
    }

    char* trimmed = trim_zeros(res + k + 1);
    free(res);
    return trimmed;
}

// 大整数减法（保证 a >= b，非负）：a - b
static char* sub_str(const char* a, const char* b) {
    int la = (int)strlen(a), lb = (int)strlen(b);
    char* res = (char*)malloc(la + 1);
    res[la] = '\0';

    int i = la - 1, j = lb - 1, k = la - 1, borrow = 0;
    while (i >= 0) {
        int diff = (a[i--] - '0') - borrow;
        if (j >= 0) diff -= (b[j--] - '0');
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        res[k--] = (char)('0' + diff);
    }

    char* trimmed = trim_zeros(res);
    free(res);
    return trimmed;
}

// 乘以 10^shift（即在末尾补 shift 个 '0'）
static char* shift_left(const char* a, int shift) {
    if (strcmp(a, "0") == 0 || shift <= 0) return trim_zeros(a);
    int la = (int)strlen(a);
    char* res = (char*)malloc(la + shift + 1);
    memcpy(res, a, la);
    memset(res + la, '0', shift);
    res[la + shift] = '\0';
    return res;
}

// 截取子串 [start, end)（若范围为空返回 "0"）
static char* slice_str(const char* s, int start, int end) {
    if (start >= end) return trim_zeros("0");
    int len = end - start;
    char* buf = (char*)malloc(len + 1);
    memcpy(buf, s + start, len);
    buf[len] = '\0';
    char* trimmed = trim_zeros(buf);
    free(buf);
    return trimmed;
}

// Karatsuba 分治核心：计算两个非负大整数的乘积
static char* karatsuba(const char* x, const char* y) {
    char* a = trim_zeros(x);
    char* b = trim_zeros(y);

    if (strcmp(a, "0") == 0 || strcmp(b, "0") == 0) {
        free(a);
        free(b);
        return trim_zeros("0");
    }

    int la = (int)strlen(a), lb = (int)strlen(b);
    int n = la > lb ? la : lb;

    // 递归终止条件：位数较少时直接用整数相乘
    if (n <= 4) {
        long long prod = atoll(a) * atoll(b);
        char buf[32];
        snprintf(buf, sizeof(buf), "%lld", prod);
        free(a);
        free(b);
        return trim_zeros(buf);
    }

    // 分成高低两半：低位长度为 m = n / 2
    int m = n / 2;
    int split_a = la > m ? la - m : 0;
    int split_b = lb > m ? lb - m : 0;

    char* A = slice_str(a, 0, split_a);      // X 高位
    char* B = slice_str(a, split_a, la);     // X 低位
    char* C = slice_str(b, 0, split_b);      // Y 高位
    char* D = slice_str(b, split_b, lb);     // Y 低位
    free(a);
    free(b);

    // 3 次递归乘法（代替普通分治的 4 次）
    // 1) AC = A * C
    char* AC = karatsuba(A, C);
    // 2) BD = B * D
    char* BD = karatsuba(B, D);
    // 3) mid = (A + B) * (C + D) - AC - BD = AD + BC
    char* ApB = add_str(A, B);
    char* CpD = add_str(C, D);
    char* ABCD = karatsuba(ApB, CpD);
    char* AC_plus_BD = add_str(AC, BD);
    char* mid = cmp_str(ABCD, AC_plus_BD) >= 0 ? sub_str(ABCD, AC_plus_BD) : trim_zeros("0");

    // 合并结果：AC * 10^(2m) + mid * 10^m + BD
    char* part1 = shift_left(AC, 2 * m);
    char* part2 = shift_left(mid, m);
    char* tmp = add_str(part1, part2);
    char* res = add_str(tmp, BD);

    free(A); free(B); free(C); free(D);
    free(AC); free(BD); free(ApB); free(CpD);
    free(ABCD); free(AC_plus_BD); free(mid);
    free(part1); free(part2); free(tmp);

    return res;
}

int main() {
    static char s1[100005], s2[100005];
    printf("请输入两个大整数（空格或回车分隔）:\n");
    if (scanf("%100000s %100000s", s1, s2) != 2) {
        return 0;
    }

    int neg = 0;
    const char* p1 = s1;
    const char* p2 = s2;
    if (*p1 == '-') { neg ^= 1; p1++; }
    else if (*p1 == '+') { p1++; }
    if (*p2 == '-') { neg ^= 1; p2++; }
    else if (*p2 == '+') { p2++; }

    char* ans = karatsuba(p1, p2);
    if (neg && strcmp(ans, "0") != 0) printf("-");
    printf("%s\n", ans);

    free(ans);
    return 0;
}
