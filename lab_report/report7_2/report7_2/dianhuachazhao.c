#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define N 10

// 定义通讯录结构体
typedef struct
{
    char name[30];
    char phone[20];
} Student;

// 根据姓名顺序查找电话号码
int Search(Student a[], int n, char name[])
{
    int i;

    for (i = 0; i < n; i++)
    {
        if (strcmp(a[i].name, name) == 0)
            return i;
    }

    return -1;
}

int main()
{
    Student a[N] =
    {
        {"ZhangSan",  "10000000001"},
        {"LiSi",      "10000000002"},
        {"WangWu",    "10000000003"},
        {"ZhaoLiu",   "10000000004"},
        {"ChenYu",    "10000000005"},
        {"LiuYang",   "10000000006"},
        {"HuangHao",  "10000000007"},
        {"ZhouJie",   "10000000008"},
        {"WuFan",     "10000000009"},
        {"XuTao",     "10000000010"}
    };

    char name[30];
    int pos;

    printf("========== 电话号码查询系统 ==========\n");
    printf("当前通讯录共有%d人。\n", N);
    printf("输入exit退出查询系统。\n");

    while (1)
    {
        printf("\n请输入要查询的姓名（汉语拼音）：");

        if (scanf("%29s", name) != 1)
            break;

        if (strcmp(name, "exit") == 0)
            break;

        pos = Search(a, N, name);

        if (pos != -1)
        {
            printf("查询成功！\n");
            printf("姓名：%s\n", a[pos].name);
            printf("电话号码：%s\n", a[pos].phone);
        }
        else
        {
            printf("查询失败，通讯录中不存在该姓名。\n");
        }
    }

    printf("感谢使用电话号码查询系统！\n");

    return 0;
}
