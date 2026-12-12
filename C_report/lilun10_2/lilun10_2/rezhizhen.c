
#include <stdio.h>

// 通过二级指针修改一级指针的指向
void redirect_ptr(int** ptr, int* target) {
    if (ptr == NULL) {
        printf("指针参数无效！\n");
        return;
    }

    if (target == NULL) {
        *ptr = NULL;
        printf("目标为空，指针已安全置空！\n");
        return;
    }

    *ptr = target;
}

int main() {
    int a = 10;
    int b = 20;
    int* p = &a;

    printf("重定向前：%d\n", *p);

    // 将指针p重定向到变量b
    redirect_ptr(&p, &b);

    if (p != NULL) {
        printf("重定向后：%d\n", *p);
    }

    // 测试目标为NULL的情况
    redirect_ptr(&p, NULL);

    if (p == NULL) {
        printf("当前指针为空，不能解引用！\n");
    }

    return 0;
}
