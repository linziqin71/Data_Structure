#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

void hanoi(int n, char src, char tmp, char tgt) {
    // 递归出口：只有一个盘子时直接移动
    if (n == 1) {
        printf("移动 1 号盘：%c --> %c\n", src, tgt);
        return;
    }

    // 将上面 n-1 个盘子移动到辅助柱
    hanoi(n - 1, src, tgt, tmp);

    // 将最大的第 n 号盘移动到目标柱
    printf("移动 %d 号盘：%c --> %c\n", n, src, tgt);

    // 将辅助柱上的 n-1 个盘子移动到目标柱
    hanoi(n - 1, tmp, src, tgt);
}

int main() {
    int n;

    printf("请输入盘子数量：");

    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("请输入正整数！\n");
        return 1;
    }

    hanoi(n, 'A', 'B', 'C');

    return 0;
}