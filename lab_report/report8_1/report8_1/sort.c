#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#define MAX 100

typedef struct {
    char name[30];
    float score;
    int rank;
} Student;

int cmp, moves;  // 成绩比较次数、整条记录的赋值次数
int comparisons[3], movements[3];

void Swap(Student* x, Student* y)
{
    Student t = *x;
    *x = *y;
    *y = t;
    moves += 3;
}

void BubbleSort(Student a[], int n)
{
    for (int i = 0; i < n - 1; i++) {
        int changed = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            cmp++;
            if (a[j].score < a[j + 1].score) {
                Swap(&a[j], &a[j + 1]);
                changed = 1;
            }
        }
        if (!changed) break;
    }
}

void InsertionSort(Student a[], int n)
{
    for (int i = 1; i < n; i++) {
        Student t = a[i];
        moves++;
        int j = i;
        while (j > 0) {
            cmp++;
            if (a[j - 1].score >= t.score) break;
            a[j] = a[j - 1];
            moves++;
            j--;
        }
        a[j] = t;
        moves++;
    }
}

void SelectionSort(Student a[], int n)
{
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) {
            cmp++;
            if (a[j].score > a[best].score)
                best = j;
        }
        if (best != i) Swap(&a[i], &a[best]);
    }
}

// 同分沿用上一人的名次，异分按当前位置排名
void SetRank(Student a[], int n)
{
    int i;
    a[0].rank = 1;
    for (i = 1; i < n; i++) {
        if (a[i].score == a[i - 1].score)
            a[i].rank = a[i - 1].rank;
        else
            a[i].rank = i + 1;
    }
}

void PrintStudents(Student a[], int n)
{
    int i;
    printf("\n========== 学生成绩统计结果 ==========\n");
    printf("名次      姓名           成绩\n");
    for (i = 0; i < n; i++)
        printf("%-10d%-15s%.2f\n", a[i].rank, a[i].name, a[i].score);
}

void Run(int id, const Student src[], int n, const char* title,
    void (*sort)(Student[], int))
{
    Student a[MAX];
    for (int i = 0; i < n; i++) a[i] = src[i];
    cmp = moves = 0;
    sort(a, n);
    comparisons[id] = cmp;
    movements[id] = moves;
    SetRank(a, n);
    printf("\n%s  比较 %d 次  移动 %d 次\n", title, cmp, moves);
    PrintStudents(a, n);
}

int main(void)
{
    Student a[MAX] = { 0 };
    int n, i;
    printf("========== 学生成绩统计系统 ==========\n");
    printf("请输入学生人数：");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("学生人数不合法！\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("\n请输入第%d名学生的姓名：", i + 1);
        if (scanf("%29s", a[i].name) != 1) {
            printf("姓名输入错误！\n");
            return 1;
        }
        printf("请输入第%d名学生的成绩：", i + 1);
        if (scanf("%f", &a[i].score) != 1) {
            printf("成绩输入错误！\n");
            return 1;
        }
        while (!(a[i].score >= 0 && a[i].score <= 100)) {
            printf("成绩不合法，请重新输入：");
            if (scanf("%f", &a[i].score) != 1) {
                printf("成绩输入错误！\n");
                return 1;
            }
        }
    }

    Run(0, a, n, "冒泡排序", BubbleSort);
    Run(1, a, n, "直接插入排序", InsertionSort);
    Run(2, a, n, "简单选择排序", SelectionSort);
    printf("\n排序方法        比较次数    移动次数\n");
    printf("冒泡排序        %-12d%d\n", comparisons[0], movements[0]);
    printf("直接插入排序    %-12d%d\n", comparisons[1], movements[1]);
    printf("简单选择排序    %-12d%d\n", comparisons[2], movements[2]);
    return 0;
}
