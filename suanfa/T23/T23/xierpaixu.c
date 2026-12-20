#include <stdio.h>

/* 希尔排序 */
void shellSort(int arr[], int n) {
    // gap 从 n/2 开始，每次减半，直到 gap = 1 之后变 0 停止
    for (int gap = n / 2; gap > 0; gap /= 2) {
        // 对每个分组做插入排序
        for (int i = gap; i < n; i++) {
            int key = arr[i];       // 取出当前要插入的元素
            int j = i - gap;        // 同组前一个元素的下标

            // 在同组内从后往前比较，比 key 大的元素后移 gap 位
            while (j >= 0 && arr[j] > key) {
                arr[j + gap] = arr[j];
                j -= gap;
            }

            arr[j + gap] = key;     // 把 key 插入正确位置
        }
    }
}

/* 打印数组 */
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = { 9, 5, 7, 3, 8, 1, 6, 2 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("排序前: ");
    printArray(arr, n);

    shellSort(arr, n);

    printf("排序后: ");
    printArray(arr, n);

    return 0;
}