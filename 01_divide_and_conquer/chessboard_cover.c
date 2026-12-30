// 棋盘覆盖问题 (Chessboard Cover) - 分治法 O(4^k)
// 课件/实验手册原题：在 2^k * 2^k 棋盘上用 L 型骨牌覆盖除特殊方格外的所有格子
#include <stdio.h>

#define MAXN 64

int board[MAXN][MAXN];
int tile = 1;  // L 型骨牌编号

// (tr, tc): 当前棋盘左上角坐标; (dr, dc): 特殊方格坐标; size: 当前边长
void chess_board(int tr, int tc, int dr, int dc, int size) {
    if (size == 1) return;
    int t = tile++;
    int s = size / 2;

    // 1. 覆盖左上角子棋盘
    if (dr < tr + s && dc < tc + s) {
        chess_board(tr, tc, dr, dc, s);
    } else {
        board[tr + s - 1][tc + s - 1] = t;
        chess_board(tr, tc, tr + s - 1, tc + s - 1, s);
    }

    // 2. 覆盖右上角子棋盘
    if (dr < tr + s && dc >= tc + s) {
        chess_board(tr, tc + s, dr, dc, s);
    } else {
        board[tr + s - 1][tc + s] = t;
        chess_board(tr, tc + s, tr + s - 1, tc + s, s);
    }

    // 3. 覆盖左下角子棋盘
    if (dr >= tr + s && dc < tc + s) {
        chess_board(tr + s, tc, dr, dc, s);
    } else {
        board[tr + s][tc + s - 1] = t;
        chess_board(tr + s, tc, tr + s, tc + s - 1, s);
    }

    // 4. 覆盖右下角子棋盘
    if (dr >= tr + s && dc >= tc + s) {
        chess_board(tr + s, tc + s, dr, dc, s);
    } else {
        board[tr + s][tc + s] = t;
        chess_board(tr + s, tc + s, tr + s, tc + s, s);
    }
}

int main() {
    // 复习笔记样例：4x4 棋盘，特殊方格在 (0, 1)
    int size = 4;
    int dr = 0, dc = 1;
    board[dr][dc] = 0;

    chess_board(0, 0, dr, dc, size);

    printf("棋盘覆盖结果（0 为特殊方格）:\n");
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%2d ", board[i][j]);
        }
        printf("\n");
    }
    return 0;
}
