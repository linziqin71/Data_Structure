
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    /* 一、空指针：必须检查后解引用 */
    int* nullPtr = NULL;

    /* 错误反例（仅供阅读）：
       printf("%d", *nullPtr);
    */

    if (nullPtr == NULL)
        puts("空指针：已拦截解引用。");

    int value = 42;
    nullPtr = &value;

    if (nullPtr != NULL)
        printf("有效指针值=%d\n", *nullPtr);

    /* 二、悬空指针：释放后不可再读取已释放内存 */
    int* heapPtr = malloc(sizeof * heapPtr);

    if (heapPtr == NULL) {
        puts("内存申请失败。");
        return 1;
    }

    *heapPtr = 88;
    printf("释放前的值=%d\n", *heapPtr);

    free(heapPtr);

    /* 错误反例（仅供阅读）：
       printf("%d", *heapPtr);
    */

    heapPtr = NULL;
    puts("释放后已置NULL，不再访问已释放区域。");

    /* 三、野指针：初始化前不可解引用 */
    /* 错误反例（仅供阅读）：
       int *wild;
       *wild = 5;
    */

    int another = 5;
    int* safePtr = &another;

    printf("已初始化指针=%d\n", *safePtr);

    /* 四、越界访问：下标必须在合法范围内 */
    int a[3] = { 10, 20, 30 };

    /* 错误反例（仅供阅读）：
       printf("%d", a[3]);
    */

    for (int i = 0; i < 3; ++i)
        printf("a[%d]=%d\n", i, a[i]);

    int requested = 3;

    if (requested < 0 || requested >= 3)
        puts("数组越界：已拒绝下标3。");

    return 0;
}
