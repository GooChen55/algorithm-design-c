// 平面最近点对问题 - 蛮力法 O(n^2)
// 第2章 蛮力法经典例题
#include <stdio.h>
#include <math.h>

typedef struct {
    double x, y;
} Point;

double dist(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

int main() {
    Point pts[] = {{0, 0}, {3, 4}, {1, 2}, {6, 8}, {2, 2.5}, {9, 1}};
    int n = sizeof(pts) / sizeof(pts[0]);

    double best = 1e18;
    int p1 = 0, p2 = 1;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double d = dist(pts[i], pts[j]);
            if (d < best) {
                best = d;
                p1 = i;
                p2 = j;
            }
        }
    }

    printf("最近点对: (%.1f, %.1f) 与 (%.1f, %.1f)，距离 = %.4f\n",
           pts[p1].x, pts[p1].y, pts[p2].x, pts[p2].y, best);
    return 0;
}
