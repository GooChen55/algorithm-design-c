#include <stdio.h>
#include <string.h>

#define MAX_NODES 200000
#define HASH_SIZE 400003   // 大于 2 * 181440 的质数，用于状态判重

typedef struct {
    char s[10];   // 9 位局面字符串 + '\0'，例如 "283164705"
    int g;        // 已走步数
    int h;        // 启发估值：错位数（不含空格 '0'）
    int f;        // f = g + h，优先队列按 f 最小出队
    int pre;      // 父节点在 pool[] 中的下标（根节点为 -1）
} Node;

// 全局数组：避免占栈空间
Node pool[MAX_NODES];
int pool_cnt = 0;

int q[MAX_NODES];          // 普通 FIFO 队列（存 pool[] 下标）
int heap[MAX_NODES];       // 小根堆优先队列（存 pool[] 下标）
int heap_size = 0;

char hash_str[HASH_SIZE][10];  // 哈希判重表

// 四个方向：上、下、左、右
int dr[4] = {-1, 1, 0, 0};
int dc[4] = {0, 0, -1, 1};

char target[10] = "123804765";

// ==================== 公共工具函数 ====================
void reset_state() {
    pool_cnt = 0;
    heap_size = 0;
    memset(hash_str, 0, sizeof(hash_str));
}

unsigned int str_hash(const char *s) {
    unsigned int h = 0;
    for (int i = 0; i < 9; ++i) {
        h = h * 131 + (unsigned char)s[i];
    }
    return h % HASH_SIZE;
}

// 若已存在返回 1；若不存在则插入并返回 0
int check_and_insert(const char *s) {
    unsigned int idx = str_hash(s);
    while (hash_str[idx][0] != '\0') {
        if (strcmp(hash_str[idx], s) == 0) return 1;
        idx = (idx + 1) % HASH_SIZE;
    }
    strcpy(hash_str[idx], s);
    return 0;
}

// 错位数：除 '0' 外，不在目标位置的数字个数
int calc_h(const char *s) {
    int h = 0;
    for (int i = 0; i < 9; ++i) {
        if (s[i] != '0' && s[i] != target[i]) h++;
    }
    return h;
}

// 计算逆序数（跳过 '0'），奇偶性相同才有解
int inv_parity(const char *s) {
    int inv = 0;
    for (int i = 0; i < 9; ++i) {
        if (s[i] == '0') continue;
        for (int j = i + 1; j < 9; ++j) {
            if (s[j] == '0') continue;
            if (s[i] > s[j]) inv++;
        }
    }
    return inv % 2;
}

// ==================== 小根堆（优先队列） ====================
int better(int a, int b) {
    if (pool[a].f != pool[b].f) return pool[a].f < pool[b].f;
    return pool[a].h < pool[b].h;
}

void heap_push(int pool_idx) {
    int i = heap_size++;
    heap[i] = pool_idx;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (better(heap[i], heap[p])) {
            int tmp = heap[i]; heap[i] = heap[p]; heap[p] = tmp;
            i = p;
        } else {
            break;
        }
    }
}

int heap_pop() {
    int res = heap[0];
    heap[0] = heap[--heap_size];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, best = i;
        if (l < heap_size && better(heap[l], heap[best])) best = l;
        if (r < heap_size && better(heap[r], heap[best])) best = r;
        if (best != i) {
            int tmp = heap[i]; heap[i] = heap[best]; heap[best] = tmp;
            i = best;
        } else {
            break;
        }
    }
    return res;
}

// ==================== 打印棋盘与路径 ====================
void print_board(const Node *nd, int show_hf) {
    if (show_hf) {
        printf("第 %d 步 (g=%d, h=%d, f=%d):\n", nd->g, nd->g, nd->h, nd->f);
    } else {
        printf("第 %d 步:\n", nd->g);
    }
    for (int i = 0; i < 9; ++i) {
        printf("%c ", nd->s[i]);
        if (i % 3 == 2) printf("\n");
    }
    printf("\n");
}

void print_solution(int goal_idx, int show_hf) {
    int path[1000], len = 0;
    for (int idx = goal_idx; idx != -1; idx = pool[idx].pre) {
        path[len++] = idx;
    }
    printf("找到最优解，共 %d 步！\n\n", pool[goal_idx].g);
    for (int i = len - 1; i >= 0; --i) {
        print_board(&pool[path[i]], show_hf);
    }
}

// ==================== 方法 1：普通队列（FIFO 盲搜） ====================
void solve_8puzzle_fifo(const char *start) {
    if (inv_parity(start) != inv_parity(target)) {
        printf("该初始状态无解（逆序数奇偶性不同）！\n");
        return;
    }

    int head = 0, tail = 0;
    int expand_cnt = 0;

    Node root;
    strcpy(root.s, start);
    root.g = 0;
    root.h = 0;
    root.f = 0;
    root.pre = -1;

    check_and_insert(root.s);
    pool[pool_cnt] = root;
    q[tail++] = pool_cnt++;

    printf("=== 方法 1：普通队列（FIFO）===\n");
    while (head < tail) {
        int cur_idx = q[head++];
        Node cur = pool[cur_idx];
        expand_cnt++;

        // 每步代价都是 1，第一次到达目标即为最少步数
        if (strcmp(cur.s, target) == 0) {
            printf("共出队扩展: %d 个节点\n", expand_cnt);
            print_solution(cur_idx, 0);
            return;
        }

        int zero = 0;
        while (cur.s[zero] != '0') zero++;
        int r = zero / 3, c = zero % 3;

        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i];
            int nc = c + dc[i];
            if (nr < 0 || nr >= 3 || nc < 0 || nc >= 3) continue;

            int npos = nr * 3 + nc;
            Node nxt;
            strcpy(nxt.s, cur.s);
            char tmp = nxt.s[zero];
            nxt.s[zero] = nxt.s[npos];
            nxt.s[npos] = tmp;

            if (check_and_insert(nxt.s)) continue;

            nxt.g = cur.g + 1;
            nxt.h = 0;
            nxt.f = 0;
            nxt.pre = cur_idx;

            pool[pool_cnt] = nxt;
            q[tail++] = pool_cnt++;
        }
    }
}

// ==================== 方法 2：优先队列（A* 分支限界） ====================
void solve_8puzzle_astar(const char *start) {
    if (inv_parity(start) != inv_parity(target)) {
        printf("该初始状态无解（逆序数奇偶性不同）！\n");
        return;
    }

    int expand_cnt = 0;

    Node root;
    strcpy(root.s, start);
    root.g = 0;
    root.h = calc_h(start);
    root.f = root.g + root.h;
    root.pre = -1;

    check_and_insert(root.s);
    pool[pool_cnt] = root;
    heap_push(pool_cnt++);

    printf("=== 方法 2：优先队列（A*）===\n");
    while (heap_size > 0) {
        int cur_idx = heap_pop();
        Node cur = pool[cur_idx];
        expand_cnt++;

        // h 不高估，首次弹出目标状态即为最少步数
        if (strcmp(cur.s, target) == 0) {
            printf("共出队扩展: %d 个节点\n", expand_cnt);
            print_solution(cur_idx, 1);
            return;
        }

        int zero = 0;
        while (cur.s[zero] != '0') zero++;
        int r = zero / 3, c = zero % 3;

        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i];
            int nc = c + dc[i];
            if (nr < 0 || nr >= 3 || nc < 0 || nc >= 3) continue;

            int npos = nr * 3 + nc;
            Node nxt;
            strcpy(nxt.s, cur.s);
            char tmp = nxt.s[zero];
            nxt.s[zero] = nxt.s[npos];
            nxt.s[npos] = tmp;

            if (check_and_insert(nxt.s)) continue;

            nxt.g = cur.g + 1;
            nxt.h = calc_h(nxt.s);
            nxt.f = nxt.g + nxt.h;
            nxt.pre = cur_idx;

            pool[pool_cnt] = nxt;
            heap_push(pool_cnt++);
        }
    }
}

int main() {
    const char *start = "283164705";

    reset_state();
    solve_8puzzle_fifo(start);

    reset_state();
    solve_8puzzle_astar(start);

    return 0;
}