#include <stdio.h>

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void moveZeroes(int nums[], int n) {
    int slow = 0;  // 下一个非零元素该放的位置

    for (int fast = 0; fast < n; fast++) {
        if (nums[fast] != 0) {
            swap(&nums[slow], &nums[fast]);
            slow++;
        }
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int nums[] = { 0, 1, 0, 3, 12 };
    int n = 5;

    printf("移动前: ");
    printArray(nums, n);

    moveZeroes(nums, n);

    printf("移动后: ");
    printArray(nums, n);

    return 0;
}