// 二分查找 (Binary Search) - 分治法 O(log n)
#include <stdio.h>

// 在升序数组 a[0..n-1] 中查找 target，找到返回下标，否则返回 -1
int binary_search(int a[], int n, int target) {
    int left = 0, right = n - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (a[mid] == target) return mid;
        else if (a[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

int main() {
    int a[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int n = sizeof(a) / sizeof(a[0]);
    int target = 23;

    int idx = binary_search(a, n, target);
    if (idx != -1) {
        printf("找到 %d，下标为 %d\n", target, idx);
    } else {
        printf("未找到 %d\n", target);
    }
    return 0;
}
