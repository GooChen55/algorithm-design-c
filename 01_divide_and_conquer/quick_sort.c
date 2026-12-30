// 快速排序 (Quick Sort)
#include <stdio.h>
#include <stdlib.h>

void quickSort(int* arr, int n) {
  int l = 0, r = n - 1;
  if (l == r) return;
  if (n <= 1) return;
  int pivot = arr[0];
  int x = 1;
  while (l < r) {
    if (x == 0) {
      if (arr[l] > pivot) {
        arr[r] = arr[l];
        r--;
        x = 1;
      } else {
        l++;
      }
    } else if (x == 1) {
      if (arr[r] < pivot) {
        arr[l] = arr[r];
        l++;
        x = 0;
      } else {
        r--;
      }
    }
  }
  int idx = l;
  arr[idx] = pivot;
  quickSort(arr, l);
  quickSort(arr + idx + 1, n - idx - 1);
}

int main() {
  int* arr = NULL;
  int cap = 0, count = 0, num;

  printf("请输入要排序的整数 (空格/回车分隔, 非数字或 Ctrl+Z 结束): \n");
  while (scanf("%d", &num) == 1) {
    if (count == cap) {
      cap = (cap == 0) ? 4 : cap * 2;
      int* temp = (int*)realloc(arr, sizeof(int) * cap);
      if (temp == NULL) {
        free(arr);
        return 1;
      }
      arr = temp;
    }
    arr[count++] = num;
  }

  quickSort(arr, count);
  for (int i = 0; i < count; i++) printf("%d ", arr[i]);
  printf("\n");
  free(arr);
  return 0;
}
