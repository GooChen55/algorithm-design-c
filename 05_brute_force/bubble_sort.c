// 冒泡排序 (Bubble Sort)
#include <stdio.h>
#include <stdlib.h>

void swap(int* a, int* b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

void bubbleSort(int* arr, int n) {
  for (int i = 0; i < n - 1; i++) {
    for (int j = n - 1; j > i; --j) {
      if (arr[j] < arr[j - 1]) swap(&arr[j], &arr[j - 1]);
    }
  }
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

  bubbleSort(arr, count);
  for (int i = 0; i < count; i++) printf("%d ", arr[i]);
  printf("\n");
  free(arr);
  return 0;
}
