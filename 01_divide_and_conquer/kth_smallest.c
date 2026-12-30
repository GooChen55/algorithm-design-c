// 第 k 小元素选择问题 (Quickselect) - 分治法（平均 O(n)）
// 借鉴快速排序的 partition 划分思想
#include <stdio.h>

void swap(int* a, int* b) {
    int t = *a; *a = *b; *b = t;
}

int partition(int a[], int l, int r) {
    int pivot = a[l];
    while (l < r) {
        while (l < r && a[r] >= pivot) r--;
        a[l] = a[r];
        while (l < r && a[l] <= pivot) l++;
        a[r] = a[l];
    }
    a[l] = pivot;
    return l;
}

// 查找 a[l..r] 中第 k 小的元素（k 从 1 开始）
int kth_smallest(int a[], int l, int r, int k) {
    if (l == r) return a[l];
    int p = partition(a, l, r);
    int left_cnt = p - l + 1;  // 包括基准元素在内的左侧元素个数
    if (k == left_cnt) return a[p];
    else if (k < left_cnt) return kth_smallest(a, l, p - 1, k);
    else return kth_smallest(a, p + 1, r, k - left_cnt);
}

int main() {
    int a[] = {34, 7, 23, 32, 5, 62, 12};
    int n = sizeof(a) / sizeof(a[0]);
    int k = 3;

    printf("第 %d 小元素 = %d\n", k, kth_smallest(a, 0, n - 1, k));
    return 0;
}
