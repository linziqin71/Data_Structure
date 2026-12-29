#include <stdio.h>

void swap(int* a, int* b) {
    int t = *a; *a = *b; *b = t;
}

void sortColors(int nums[], int n) {
    int low = 0;        // 0 区的右边界
    int mid = 0;        // 扫描指针
    int high = n - 1;   // 2 区的左边界

    while (mid <= high) {
        if (nums[mid] == 0) {
            swap(&nums[low], &nums[mid]);
            low++;
            mid++;
        }
        else if (nums[mid] == 1) {
            mid++;
        }
        else {  // nums[mid] == 2
            swap(&nums[mid], &nums[high]);
            high--;
            // 注意：mid 不动！
        }
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int nums[] = { 2, 0, 2, 1, 1, 0 };
    int n = 6;

    printf("排序前: ");
    printArray(nums, n);

    sortColors(nums, n);

    printf("排序后: ");
    printArray(nums, n);
    return 0;
}