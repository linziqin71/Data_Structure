#include <stdio.h>

void printArray(int arr[], int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i < n - 1) printf(", ");
    }
    printf("]\n");
}

int main() {
    int arr[] = { 5, 2, 8, 1, 9 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("初始数组: ");
    printArray(arr, n);

    // 冒泡排序（升序）
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;  // 标记本轮是否发生交换

        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                // 交换相邻元素
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }

        printf("第 %d 轮排序后: ", i + 1);
        printArray(arr, n);

        // 如果本轮没有发生交换，说明已经有序，可提前结束
        if (swapped == 0) {
            printf("（本轮无交换，数组已有序，提前结束）\n");
            break;
        }
    }

    printf("最终排序结果: ");
    printArray(arr, n);

    return 0;
}