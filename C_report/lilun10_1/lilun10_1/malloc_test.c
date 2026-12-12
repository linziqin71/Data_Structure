
#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, i;
    float* score;
    float sum = 0, avg, max, min;

    printf("请输入学生人数：");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("学生人数输入错误！\n");
        return 1;
    }

    // 动态申请内存
    score = (float*)malloc(n * sizeof(float));

    // 判断内存是否申请成功
    if (score == NULL) {
        printf("内存申请失败！\n");
        return 1;
    }

    // 输入学生成绩
    printf("请输入%d名学生的成绩：\n", n);
    for (i = 0; i < n; i++) {
        if (scanf("%f", &score[i]) != 1 ||
            score[i] < 0 || score[i] > 100) {
            printf("成绩输入错误！\n");
            free(score);
            return 1;
        }
    }

    max = min = score[0];

    // 计算总分、最高分和最低分
    for (i = 0; i < n; i++) {
        sum += score[i];

        if (score[i] > max) {
            max = score[i];
        }

        if (score[i] < min) {
            min = score[i];
        }
    }

    avg = sum / n;

    printf("\n班级成绩统计结果：\n");
    printf("平均分：%.2f\n", avg);
    printf("最高分：%.2f\n", max);
    printf("最低分：%.2f\n", min);

    // 释放动态申请的内存
    free(score);
    score = NULL;

    return 0;
}
