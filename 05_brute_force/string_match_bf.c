// 朴素字符串匹配 (BF 算法) - 蛮力法 O(nm)
// 期末复习第2章经典例题
#include <stdio.h>
#include <string.h>

int bf_match(const char* text, const char* pat) {
    int n = (int)strlen(text);
    int m = (int)strlen(pat);
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && text[i + j] == pat[j]) {
            j++;
        }
        if (j == m) return i;  // 匹配成功，返回起始下标
    }
    return -1;
}

int main() {
    const char* text = "ababcabcacbab";
    const char* pat  = "abcac";

    int pos = bf_match(text, pat);
    if (pos != -1) {
        printf("匹配成功，起始下标 = %d\n", pos);
    } else {
        printf("匹配失败\n");
    }
    return 0;
}
