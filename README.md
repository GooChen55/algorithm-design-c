# Algorithm Design and Analysis (C)

《算法设计与分析》全 7 章经典算法 C 语言实现，按算法思想分类整理，共 48 个独立可运行的 `.c` 文件。

## 目录结构

| 目录 | 对应章节 | 文件数 | 包含算法 |
| :--- | :--- | :---: | :--- |
| `00_intro/` | 第1章 绪论 | 1 | `gcd_euclid.c`（欧几里得算法） |
| `01_divide_and_conquer/` | 第3章 递归与分治 | 8 | `binary_search.c`, `big_int_multiply.c`, `chessboard_cover.c`, `hanoi.c`, `integer_partition.c`, `kth_smallest.c`, `merge_sort.c`, `quick_sort.c` |
| `02_dp/` | 第4章 动态规划 | 7 | `image_compression_dp.c`, `knapsack_01_dp.c`, `lcs_dp.c`, `matrix_chain_dp.c`, `max_subarray_dp.c`, `rod_cutting_dp.c`, `tsp_dp.c` |
| `03_backtracking_dfs/` | 第6章 回溯法（DFS） | 8 | `combination.c`, `graph_coloring_dfs.c`, `knapsack_01_dfs.c`, `loading_dfs.c`, `luogu_kaoji_dfs.c`, `n_queens_dfs.c`, `permutation.c`, `subset_enum.c` |
| `04_branch_and_bound_bfs/` | 第7章 分支限界（BFS） | 7 | `eight_puzzle_bnb.c`, `knapsack_01_bnb.c`, `loading_bnb_array.c`, `loading_bnb_parent.c`, `maze_bfs.c`, `sssp_bnb.c`, `tsp_bnb.c` |
| `05_brute_force/` | 第2章 蛮力法 | 8 | `bubble_sort.c`, `closest_pair_bf.c`, `insert_sort.c`, `knapsack_01_bitmask.c`, `knapsack_01_recursive.c`, `selection_sort.c`, `shell_sort.c`, `string_match_bf.c` |
| `06_greedy/` | 第5章 贪心算法 | 9 | `activity_selection_greedy.c`, `coin_change_greedy.c`, `dijkstra_sssp.c`, `fractional_knapsack_greedy.c`, `huffman_coding.c`, `kruskal_mst.c`, `multi_machine_scheduling.c`, `optimal_loading_greedy.c`, `prim_mst.c` |

## 编译与运行

```bash
gcc 02_dp/knapsack_01_dp.c -o knapsack_01_dp
./knapsack_01_dp
```

> 注：`05_brute_force/closest_pair_bf.c` 使用了 `sqrt()`，在 GCC 下请加上 `-lm`。
