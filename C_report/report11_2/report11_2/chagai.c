#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* 成绩表结构体 */
typedef struct {
    int* data;
    size_t count;
    size_t capacity;
} ScoreList;

/* 全局变量与文件作用域静态变量 */
int total_added = 0;
static int pass_line = 60;

/* 初始化成绩表 */
int scores_init(ScoreList* list) {
    if (list == NULL) return 0;

    list->data = malloc(3 * sizeof * list->data);
    list->count = 0;
    list->capacity = list->data ? 3 : 0;

    return list->data != NULL;
}

/* 新增成绩与动态扩容 */
int scores_add(ScoreList* list, int score, int simulate_failure) {
    if (list == NULL || list->data == NULL ||
        score < 0 || score > 100)
        return 0;

    if (list->count == list->capacity) {
        if (list->capacity > SIZE_MAX / 2 / sizeof(int))
            return 0;

        size_t new_capacity = list->capacity * 2;

        int* tmp = simulate_failure ? NULL :
            realloc(list->data, new_capacity * sizeof * list->data);

        if (tmp == NULL) {
            printf("Growth failure: count=%zu capacity=%zu; original data kept.\n",
                list->count, list->capacity);
            return 0;
        }

        list->data = tmp;
        list->capacity = new_capacity;

        printf("Growth success: count=%zu capacity=%zu\n",
            list->count, list->capacity);
    }

    list->data[list->count++] = score;
    return 1;
}

/* 删除指定下标的成绩 */
int scores_delete(ScoreList* list, size_t index) {
    if (list == NULL || index >= list->count)
        return 0;

    for (size_t i = index + 1; i < list->count; ++i)
        list->data[i - 1] = list->data[i];

    --list->count;
    return 1;
}

/* 查询指定下标的成绩 */
int scores_query(const ScoreList* list, size_t index, int* result) {
    if (list == NULL || result == NULL || index >= list->count)
        return 0;

    *result = list->data[index];
    return 1;
}

/* 成绩统计报告 */
void scores_report(const ScoreList* list) {
    static int calls = 0;  /* 静态局部变量 */
    long long sum = 0;     /* 普通局部变量 */
    size_t passed = 0;

    ++calls;

    if (list == NULL) return;

    /* 使用 calloc 分配频数统计数组 */
    int* freq = calloc(101, sizeof * freq);

    if (freq == NULL) {
        puts("Frequency allocation failed.");
        return;
    }

    /* 验证 calloc 初始化为零 */
    for (int score = 0; score <= 100; ++score) {
        if (freq[score] != 0) {
            puts("calloc initial state invalid.");
            free(freq);
            return;
        }
    }

    /* 统计总分、及格人数及成绩频数 */
    for (size_t i = 0; i < list->count; ++i) {
        int score = list->data[i];
        sum += score;

        if (score >= pass_line)
            ++passed;

        ++freq[score];
    }

    printf("Report call=%d, current count=%zu, lifetime added=%d, passed=%zu\n",
        calls, list->count, total_added, passed);

    if (list->count)
        printf("Average=%.2f\n", (double)sum / list->count);
    else
        puts("No scores; average omitted.");

    printf("Frequency at 60=%d, at 90=%d\n",
        freq[60], freq[90]);

    /* 释放频数数组 */
    free(freq);
    freq = NULL;
}

/* 销毁成绩表并释放内存 */
void scores_destroy(ScoreList* list) {
    if (list == NULL) return;

    free(list->data);
    list->data = NULL;
    list->count = list->capacity = 0;
}

/* 主函数 */
int main(int argc, char** argv) {
    ScoreList list;

    /* 判断是否模拟扩容失败 */
    int fail_once =
        (argc > 1 && strcmp(argv[1], "--fail-once") == 0);

    int demo[] = { 90, 60, 75, 100, 48, 82, 67, 95, 55, 70 };

    /* 初始化成绩表 */
    if (!scores_init(&list)) {
        puts("Initial allocation failed.");
        return 1;
    }

    /* 连续新增10个成绩 */
    for (size_t i = 0; i < sizeof demo / sizeof demo[0]; ++i) {
        if (!scores_add(&list, demo[i], fail_once)) {
            printf("Addition stopped at index %zu; count=%zu capacity=%zu\n",
                i, list.count, list.capacity);
            break;
        }

        ++total_added;

        if (list.capacity > 3)
            fail_once = 0;
    }

    printf("State after insertion: count=%zu capacity=%zu total_added=%d\n",
        list.count, list.capacity, total_added);

    /* 测试非法下标查询 */
    int score;

    if (!scores_query(&list, 999, &score))
        puts("Invalid query index rejected.");

    /* 删除首部、中间和尾部记录 */
    if (list.count >= 3) {
        scores_delete(&list, 0);
        scores_delete(&list, list.count / 2);
        scores_delete(&list, list.count - 1);

        puts("Deleted first, middle, last records.");
    }

    /* 演示局部变量的作用域与变量遮蔽 */
    int value = 10;

    printf("Outer value=%d\n", value);

    {
        int value = 20;
        printf("Inner shadowing value=%d\n", value);
    }

    printf("Outer value after block=%d\n", value);

    /* 连续调用三次统计函数 */
    for (int i = 0; i < 3; ++i)
        scores_report(&list);

    /* 释放所有动态内存 */
    scores_destroy(&list);

    printf("After cleanup: data=%p count=%zu capacity=%zu\n",
        (void*)list.data, list.count, list.capacity);

    return 0;
}