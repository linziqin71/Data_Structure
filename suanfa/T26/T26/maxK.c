#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void swap(int* a, int* b) {
    int t = *a; *a = *b; *b = t;
}

// 和之前学的 partition 完全一样
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

// 随机化：避免有序数组导致最坏情况 O(n^2)
int randomPartition(int arr[], int low, int high) {
    int r = low + rand() % (high - low + 1);
    swap(&arr[r], &arr[high]);
    return partition(arr, low, high);
}

// 快速选择：找第 k 大（即升序下标 n-k）
int quickSelect(int arr[], int low, int high, int target) {
    if (low == high) return arr[low];

    int p = randomPartition(arr, low, high);

    if (p == target) {
        return arr[p];          // 基准正好是目标
    }
    else if (p < target) {
        return quickSelect(arr, p + 1, high, target);  // 只搜右边
    }
    else {
        return quickSelect(arr, low, p - 1, target);   // 只搜左边
    }
}

int findKthLargest(int nums[], int n, int k) {
    srand(time(NULL));
    int target = n - k;         // 第 k 大 = 升序下标 n-k
    return quickSelect(nums, 0, n - 1, target);
}

int main() {
    int nums[] = { 3, 2, 1, 5, 6, 4 };
    int n = 6, k = 2;
    printf("第 %d 大元素: %d\n", k, findKthLargest(nums, n, k));
    return 0;
}