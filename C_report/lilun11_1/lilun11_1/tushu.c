#include <stdio.h>

// 声明图书结构体类型
struct Book {
    char name[50];
    char author[30];
    float price;
};

int main(void) {
    // 定义并初始化结构体变量
    struct Book book = { "C语言程序设计", "谭浩强", 45.0 };

    // 输出修改前的图书信息
    printf("修改前的图书信息：\n");
    printf("书名：%s\n", book.name);
    printf("作者：%s\n", book.author);
    printf("价格：%.2f元\n", book.price);

    // 使用成员运算符修改价格
    book.price = 39.8;

    // 输出修改后的图书信息
    printf("\n修改后的图书信息：\n");
    printf("书名：%s\n", book.name);
    printf("作者：%s\n", book.author);
    printf("价格：%.2f元\n", book.price);

    return 0;
}