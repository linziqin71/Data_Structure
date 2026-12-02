#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX 100

// 顺序查找
int SequentialSearch(int a[], int n, int key)
{
    int i;
    for (i = 0; i < n; i++)
    {
        if (a[i] == key)
            return i;
    }
    return -1;
}

// 折半查找
int BinarySearch(int a[], int n, int key)
{
    int low = 0, high = n - 1;
    int mid;

    while (low <= high)
    {
        mid = (low + high) / 2;

        if (a[mid] == key)
            return mid;
        else if (a[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

int main()
{
    int a[MAX];
    int n, i, j, temp, key, pos;

    printf("请输入数组元素个数：");
    scanf("%d", &n);

    if (n <= 0 || n > MAX)
    {
        printf("元素个数不合法！\n");
        return 1;
    }

    printf("请输入%d个整数：\n", n);
    for (i = 0; i < n; i++)
        scanf("%d", &a[i]);

    printf("请输入要查找的元素：");
    scanf("%d", &key);

    // 顺序查找
    pos = SequentialSearch(a, n, key);

    if (pos != -1)
        printf("顺序查找成功，元素位于原数组第%d个位置。\n", pos + 1);
    else
        printf("顺序查找失败，未找到该元素。\n");

    // 使用冒泡排序将数组按升序排列
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - 1 - i; j++)
        {
            if (a[j] > a[j + 1])
            {
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }

    printf("排序后的数组：");
    for (i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");

    // 折半查找
    pos = BinarySearch(a, n, key);

    if (pos != -1)
        printf("折半查找成功，元素位于排序后数组第%d个位置。\n", pos + 1);
    else
        printf("折半查找失败，未找到该元素。\n");

    return 0;
}
