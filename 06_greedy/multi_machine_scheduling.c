// 多机调度问题 - 贪心算法 O(n log n)
// 实验指导手册提高题：按加工时间降序，每次分配给当前负载最小的机器
#include <stdio.h>

#define N 7
#define M 3

void sort_desc(int t[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (t[j] > t[i]) {
                int tmp = t[i]; t[i] = t[j]; t[j] = tmp;
            }
        }
    }
}

int main() {
    int jobs[N] = {2, 14, 4, 16, 6, 5, 3};
    int load[M] = {0};

    sort_desc(jobs, N);

    printf("多机调度分配过程 (%d 台机器):\n", M);
    for (int i = 0; i < N; i++) {
        int min_m = 0;
        for (int j = 1; j < M; j++) {
            if (load[j] < load[min_m]) min_m = j;
        }
        load[min_m] += jobs[i];
        printf("  作业(耗时%2d) -> 机器 %d (当前负载=%2d)\n", jobs[i], min_m + 1, load[min_m]);
    }

    int makespan = load[0];
    for (int j = 1; j < M; j++) {
        if (load[j] > makespan) makespan = load[j];
    }
    printf("最短总完工时间 = %d\n", makespan);
    return 0;
}
