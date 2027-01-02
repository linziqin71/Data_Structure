#include <stdio.h>

/**
 * 返回两个下标（从 1 开始），通过 result 数组带出
 * 返回值：1 表示找到，0 表示未找到
 */
int twoSum(int numbers[], int n, int target, int result[2]) {
    int left = 0;
    int right = n - 1;

    while (left < right) {
        int sum = numbers[left] + numbers[right];

        if (sum == target) {
            result[0] = left + 1;   // 下标从 1 开始
            result[1] = right + 1;
            return 1;
        }
        else if (sum < target) {
            left++;                 // 和太小，左指针右移
        }
        else {
            right--;                // 和太大，右指针左移
        }
    }

    return 0;  // 未找到
}

int main() {
    int numbers[] = { 2, 7, 11, 15 };
    int n = 4;
    int target = 9;
    int result[2];

    if (twoSum(numbers, n, target, result)) {
        printf("找到: 下标 [%d, %d]\n", result[0], result[1]);
        printf("对应元素: %d + %d = %d\n",
            numbers[result[0] - 1],
            numbers[result[1] - 1],
            target);
    }
    else {
        printf("未找到\n");
    }

    return 0;
}