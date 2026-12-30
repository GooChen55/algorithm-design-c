// 哈夫曼编码 (Huffman Coding) - 贪心算法 O(n^2)
#include <stdio.h>
#include <string.h>

#define MAXN 20
#define MAXT (2 * MAXN)

typedef struct {
    char ch;
    int weight;
    int parent, left, right;
} Node;

Node tree[MAXT];

void print_codes(int root, char code[], int depth) {
    if (tree[root].left == -1 && tree[root].right == -1) {
        code[depth] = '\0';
        printf("  %c (权=%2d): %s\n", tree[root].ch, tree[root].weight, code);
        return;
    }
    if (tree[root].left != -1) {
        code[depth] = '0';
        print_codes(tree[root].left, code, depth + 1);
    }
    if (tree[root].right != -1) {
        code[depth] = '1';
        print_codes(tree[root].right, code, depth + 1);
    }
}

int main() {
    char chars[] = {'a', 'b', 'c', 'd', 'e', 'f'};
    int weights[] = {45, 13, 12, 16, 9, 5};
    int n = 6;
    int total_nodes = 2 * n - 1;

    for (int i = 0; i < n; i++) {
        tree[i] = (Node){chars[i], weights[i], -1, -1, -1};
    }

    // 每次合并权值最小的两棵无父节点子树
    for (int i = n; i < total_nodes; i++) {
        int m1 = -1, m2 = -1;
        for (int j = 0; j < i; j++) {
            if (tree[j].parent != -1) continue;
            if (m1 == -1 || tree[j].weight < tree[m1].weight) {
                m2 = m1;
                m1 = j;
            } else if (m2 == -1 || tree[j].weight < tree[m2].weight) {
                m2 = j;
            }
        }
        tree[m1].parent = i;
        tree[m2].parent = i;
        tree[i] = (Node){'\0', tree[m1].weight + tree[m2].weight, -1, m1, m2};
    }

    char code[MAXN];
    printf("哈夫曼编码表:\n");
    print_codes(total_nodes - 1, code, 0);
    return 0;
}
