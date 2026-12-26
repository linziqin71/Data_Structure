#include <stdio.h>

/* 选择排序函数：升序排序 */
void selectionSort(int arr[], int n) {
    int i, j, minIndex, temp;

    // 外层循环：控制已排序区的边界
    // i 表示当前需要放置最小值的"位置"
    // 共需 n-1 轮（最后一个元素自然有序）
    for (i = 0; i < n - 1; i++) {
        minIndex = i;  // 假设当前 i 位置的元素是最小的

        // 内层循环：在未排序区 [i+1, n-1] 中寻找真正的最小值下标
        for (j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;   // 更新最小值下标
            }
        }

        // 如果最小值不在 i 位置，则交换
        if (minIndex != i) {
            temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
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
    int arr[] = { 64, 25, 12, 22, 11 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("排序前: ");
    printArray(arr, n);

    selectionSort(arr, n);

    printf("排序后: ");
    printArray(arr, n);

    return 0;
}