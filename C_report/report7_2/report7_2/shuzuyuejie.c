
#include <stdio.h>

int main(void) {
    int score = 95;
    int data[3] = { 10, 20, 30 };
    int count = 7;
    static int flag = 1;
    int index;

    puts("合法下标仅为 0、1、2；以下重复3轮安全访问。");

    for (int round = 1; round <= 3; ++round) {
        printf("第%d轮：", round);

        for (index = 0; index < 3; ++index) {
            printf(" data[%d]=%d", index, data[index]);
        }

        putchar('\n');
    }

    /* 下列访问只作静态分析，不执行：
       printf("%d", data[-1]); // 越界：未定义行为
       printf("%d", data[3]);  // 越界：未定义行为
       printf("%d", data[4]);  // 越界：未定义行为

       即使某次恰巧打印95、7或1，也不能证明
       该下标与score、count或flag存在固定映射。
       不应利用数组越界访问其他独立变量。
    */

    /* 变量只按题面定义；不通过变量名或指针读取它们。
       抑制部分编译器对未使用变量的提示。 */
    (void)score;
    (void)count;
    (void)flag;

    return 0;
}
