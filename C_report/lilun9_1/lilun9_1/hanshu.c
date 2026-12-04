#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

// 判断是否优秀
int excellent(int score) {
    if (score >= 90 && score <= 100)
        return 1;
    else
        return 0;
}

// 判断是否合格
int qualified(int score) {
    if (score >= 60 && score < 90)
        return 1;
    else
        return 0;
}

// 判断是否不合格
int unqualified(int score) {
    if (score >= 0 && score < 60)
        return 1;
    else
        return 0;
}

int main() {
    int score;
    int i;

    // 定义函数指针数组
    int (*judge[3])(int) = {
        excellent,
        qualified,
        unqualified
    };

    // 存储评定名称
    char* name[3] = { "优秀", "合格", "不合格" };

    printf("请输入成绩：");
    scanf("%d", &score);

    if (score < 0 || score > 100) {
        printf("成绩输入错误！\n");
        return 0;
    }

    // 依次调用函数指针数组中的函数
    for (i = 0; i < 3; i++) {
        if (judge[i](score)) {
            printf("%s：是\n", name[i]);
        }
        else {
            printf("%s：否\n", name[i]);
        }
    }

    return 0;
}
