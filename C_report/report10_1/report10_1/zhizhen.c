#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <limits.h>

/* 通过指针参数同时返回三个计算结果。 */
void analyze(int a, int b, int* sum, int* diff, int* product) {
    if (sum == NULL || diff == NULL || product == NULL) {
        puts("错误：输出指针不能为NULL，本次不写入结果。");
        return;
    }
    /* 用long long先计算，避免int有符号溢出。 */
    long long s = (long long)a + b;
    long long d = (long long)a - b;
    long long p = (long long)a * b;
    if (s < INT_MIN || s > INT_MAX || d < INT_MIN || d > INT_MAX ||
        p < INT_MIN || p > INT_MAX) {
        puts("错误：结果超出int范围，本次不写入结果。");
        return;
    }
    *sum = (int)s;
    *diff = (int)d;
    *product = (int)p;
}

int main(void) {
    int a, b, sum = 0, diff = 0, product = 0;
    printf("请输入两个整数(a b)：");
    if (scanf("%d %d", &a, &b) != 2) {
        puts("输入错误。请提供两个整数。");
        return 1;
    }
    analyze(a, b, &sum, &diff, &product);
    /* 主程序也检查结果范围，避免把错误情形的初始值当作计算结果。 */
    long long s = (long long)a + b, d = (long long)a - b;
    long long p = (long long)a * b;
    if (s < INT_MIN || s > INT_MAX || d < INT_MIN || d > INT_MAX ||
        p < INT_MIN || p > INT_MAX) return 1;
    printf("和=%d\n差=%d\n积=%d\n", sum, diff, product);
    puts("NULL指针防御测试：");
    analyze(a, b, NULL, &diff, &product);
    return 0;
}