// 归并排序 (Merge Sort)
#include <stdio.h>
#include <stdlib.h>

// 合并两个有序区间：[left, mid] 和 [mid + 1, right]
void merge(int* arr, int* temp, int left, int mid, int right) {
  int i = left;
  int j = mid + 1;
  int k = left;

  while (i <= mid && j <= right) {
    if (arr[i] <= arr[j]) {
      temp[k++] = arr[i++];
    } else {
      temp[k++] = arr[j++];
    }
  }
  while (i <= mid) {
    temp[k++] = arr[i++];
  }
  while (j <= right) {
    temp[k++] = arr[j++];
  }

  // 把排好的这一段拷回原数组
  for (int p = left; p <= right; ++p) {
    arr[p] = temp[p];
  }
}

void mergeSortHelper(int* arr, int* temp, int left, int right) {
  if (left >= right) {
    return;
  }
  int mid = left + (right - left) / 2;
  mergeSortHelper(arr, temp, left, mid);
  mergeSortHelper(arr, temp, mid + 1, right);
  merge(arr, temp, left, mid, right);
}

void mergeSort(int* arr, int n) {
  if (n <= 1) {
    return;
  }
  int* temp = (int*)malloc(sizeof(int) * n);
  if (temp == NULL) {
    return;
  }
  mergeSortHelper(arr, temp, 0, n - 1);
  free(temp);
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

  mergeSort(arr, count);
  for (int i = 0; i < count; i++) printf("%d ", arr[i]);
  printf("\n");
  free(arr);
  return 0;
}
