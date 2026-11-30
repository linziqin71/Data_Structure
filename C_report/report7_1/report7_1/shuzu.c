#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#define N 20

int main(void) {
    int a[N], target, sum = 0, maxValue, found = -1;
    int* p, * left, * right;

    printf("请输入20个整数：\n");
    for (p = a; p < a + N; ++p) {
        if (scanf("%d", p) != 1) {
            puts("输入错误：需要20个整数。");
            return 1;
        }
    }

    printf("数组首元素地址=%p，末元素地址=%p\n",
        (void*)a, (void*)(a + N - 1));
    printf("指针p初始=%p，下一个位置=%p\n",
        (void*)a, (void*)(a + 1));

    maxValue = *a;
    for (p = a; p < a + N; ++p) {
        sum += *p;
        if (*p > maxValue)
            maxValue = *p;
    }
    printf("求和=%d，最大值=%d\n", sum, maxValue);

    printf("请输入查找值：");
    if (scanf("%d", &target) != 1)
        return 1;

    for (p = a; p < a + N; ++p) {
        if (*p == target) {
            found = (int)(p - a);
            break;
        }
    }

    if (found >= 0)
        printf("首次出现位置(从0开始)=%d\n", found);
    else
        puts("未找到指定值。");

    for (left = a, right = a + N - 1;
        left < right;
        ++left, --right) {
        int temp = *left;
        *left = *right;
        *right = temp;
    }

    puts("逆序结果：");
    for (p = a; p < a + N; ++p)
        printf("%d%c", *p,
            p == a + N - 1 ? '\n' : ' ');

    return 0;
}
