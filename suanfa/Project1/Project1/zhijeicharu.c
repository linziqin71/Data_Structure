#include <stdio.h>

void insertionSort(int arr[], int n) {
    // i 表示当前要插入的元素下标，从 1 开始
    for (int i = 1; i < n; i++) {
        int key = arr[i];   // 取出当前要插入的元素
        int j = i - 1;      // j 指向已排序区的最后一个元素

        // 从后往前扫描已排序区，比 key 大的元素统统后移一位
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];   // 后移
            j--;                   // 继续往前比较
        }

        arr[j + 1] = key;   // 把 key 放入空出的位置
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = { 5, 3, 8, 4, 2 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("排序前: ");
    printArray(arr, n);

    insertionSort(arr, n);

    printf("排序后: ");
    printArray(arr, n);

    return 0;
}