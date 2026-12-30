// 活动安排问题 - 贪心算法 O(n log n)
// 策略：按结束时间升序排序，每次选最早结束且与上一个相容的活动
#include <stdio.h>

typedef struct {
    int id;
    int start;
    int finish;
} Activity;

void sort_by_finish(Activity a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[j].finish < a[i].finish) {
                Activity tmp = a[i];
                a[i] = a[j];
                a[j] = tmp;
            }
        }
    }
}

int main() {
    Activity a[] = {
        {1, 1, 4}, {2, 3, 5}, {3, 0, 6}, {4, 5, 7},
        {5, 3, 8}, {6, 5, 9}, {7, 6, 10}, {8, 8, 11},
        {9, 8, 12}, {10, 2, 13}, {11, 12, 14}
    };
    int n = sizeof(a) / sizeof(a[0]);

    sort_by_finish(a, n);

    int last_finish = -1;
    int cnt = 0;
    printf("选中的相容活动:\n");
    for (int i = 0; i < n; i++) {
        if (a[i].start >= last_finish) {
            printf("  活动 %d [%d, %d)\n", a[i].id, a[i].start, a[i].finish);
            last_finish = a[i].finish;
            cnt++;
        }
    }
    printf("最多安排活动数 = %d\n", cnt);
    return 0;
}
