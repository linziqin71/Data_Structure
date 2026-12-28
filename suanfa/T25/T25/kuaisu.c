#include <stdio.h>

/* 交换两个元素 */
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* Lomuto 分区函数
 * 以 arr[high] 为基准，返回基准最终所在的下标
 */
int partition(int arr[], int low, int high) {
    int pivot = arr[high];   // 选最后一个元素为基准
    int i = low - 1;         // i 指向"小于基准区"的最后一个位置

    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {   // 发现小于等于基准的元素
            i++;                 // 扩展"小于基准区"
            swap(&arr[i], &arr[j]);
        }
    }
    // 把基准放到正确位置：i+1
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

/* 快速排序递归函数 */
void quickSort(int arr[], int low, int high) {
    if (low < high) {                       // 递归终止条件
        int pivotIndex = partition(arr, low, high);  // 分区，获取基准位置
        quickSort(arr, low, pivotIndex - 1);         // 递归左子数组
        quickSort(arr, pivotIndex + 1, high);        // 递归右子数组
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
    int arr[] = { 10, 7, 8, 9, 1, 5 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("排序前: ");
    printArray(arr, n);

    quickSort(arr, 0, n - 1);

    printf("排序后: ");
    printArray(arr, n);

    return 0;
}