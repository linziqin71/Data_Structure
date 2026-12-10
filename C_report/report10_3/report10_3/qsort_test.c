#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

/* 整数：显式比较，避免x-y引发溢出。 */
int cmp_int(const void* pa, const void* pb) {
    int a = *(const int*)pa;
    int b = *(const int*)pb;
    return (a > b) - (a < b);
}

/* 浮点数：对NaN采用明确排序规则，将其放在末尾。 */
int cmp_double(const void* pa, const void* pb) {
    double a = *(const double*)pa;
    double b = *(const double*)pb;
    int an = (a != a), bn = (b != b);
    if (an || bn) return an - bn;
    return (a > b) - (a < b);
}

/* 元素是char*，传入的是该元素的地址，所以转换成char* const*。 */
int cmp_string(const void* pa, const void* pb) {
    const char* a = *(char* const*)pa;
    const char* b = *(char* const*)pb;
    return strcmp(a, b);
}

/* 错误比较函数（不要调用）：
int bad_cmp(const void *pa, const void *pb) {
    return *(const int *)pa - *(const int *)pb;
}
问题：INT_MAX - INT_MIN可能有符号溢出，属于未定义行为。
*/

int main(void) {
    int integers[] = { INT_MAX, 3, -2, INT_MIN, 3 };
    double decimals[] = { 3.5, -2.0, 0.0, 3.5, 1.25 };
    char* words[] = { "pear", "apple", "banana", "apple", "kiwi" };
    size_t ni = sizeof integers / sizeof integers[0];
    size_t nd = sizeof decimals / sizeof decimals[0];
    size_t ns = sizeof words / sizeof words[0];

    qsort(integers, ni, sizeof integers[0], cmp_int);
    qsort(decimals, nd, sizeof decimals[0], cmp_double);
    qsort(words, ns, sizeof words[0], cmp_string);

    puts("整数升序：");
    for (size_t i = 0; i < ni; ++i) printf("%d ", integers[i]);
    putchar('\n');
    puts("浮点数升序：");
    for (size_t i = 0; i < nd; ++i) printf("%.2f ", decimals[i]);
    putchar('\n');
    puts("字符串字典序：");
    for (size_t i = 0; i < ns; ++i) printf("%s ", words[i]);
    putchar('\n');
    return 0;
}