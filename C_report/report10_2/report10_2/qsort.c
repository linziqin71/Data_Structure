#define  _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 6

typedef struct {
    char name[32];
    int score;
} Student;

/* 比较函数返回负数、零、正数，不直接使用两个成绩相减。 */
int by_score_asc(const void* pa, const void* pb) {
    const Student* a = (const Student*)pa;
    const Student* b = (const Student*)pb;
    if (a->score < b->score) return -1;
    if (a->score > b->score) return 1;
    return strcmp(a->name, b->name); /* 同分按姓名排序 */
}

int by_score_desc(const void* pa, const void* pb) {
    const Student* a = (const Student*)pa;
    const Student* b = (const Student*)pb;
    if (a->score > b->score) return -1;
    if (a->score < b->score) return 1;
    return strcmp(a->name, b->name);
}

int by_name(const void* pa, const void* pb) {
    const Student* a = (const Student*)pa;
    const Student* b = (const Student*)pb;
    int c = strcmp(a->name, b->name);
    if (c != 0) return c;
    return by_score_asc(pa, pb);
}

void print_students(const Student students[], size_t n) {
    for (size_t i = 0; i < n; ++i)
        printf("%-10s %d\n", students[i].name, students[i].score);
}

int main(void) {
    const Student original[N] = {
        {"Zhang", 88}, {"Li", 95}, {"Wang", 88},
        {"Chen", 72}, {"Zhao", 95}, {"Sun", 80}
    };
    Student students[N];
    int choice;
    while (1) {
        puts("\n1. 成绩升序  2. 成绩降序  3. 姓名字典序  0. 退出");
        printf("请选择：");
        if (scanf("%d", &choice) != 1) {
            puts("输入错误，程序结束。");
            return 1;
        }
        if (choice == 0) break;
        if (choice < 1 || choice > 3) {
            puts("无效选项，请输入0~3。");
            continue;
        }
        memcpy(students, original, sizeof students); /* 每次从原始顺序开始 */
        int (*cmp)(const void*, const void*) =
            choice == 1 ? by_score_asc :
            choice == 2 ? by_score_desc : by_name;
        qsort(students, N, sizeof students[0], cmp);
        print_students(students, N);
    }
    return 0;
}