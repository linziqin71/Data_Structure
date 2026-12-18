#include <stdio.h>

// 声明商品结构体类型
struct Goods {
    char name[30];
    float purchasePrice;
    float retailPrice;
    int stock;
};

// 定义独立的打印函数，以结构体作为函数参数
void printGoods(struct Goods goods) {
    printf("%s\t\t%.2f\t\t%.2f\t\t%d\n",
        goods.name,
        goods.purchasePrice,
        goods.retailPrice,
        goods.stock);
}

int main(void) {
    int i;

    // 定义并初始化包含四种商品的结构体数组
    struct Goods goods[4] = {
        { "矿泉水", 1.00, 2.00, 100 },
        { "方便面", 2.50, 4.50, 80 },
        { "纯牛奶", 3.00, 5.00, 60 },
        { "巧克力", 4.00, 6.50, 50 }
    };

    // 输出表头
    printf("便利店商品信息表\n");
    printf("商品名称\t进货价(元)\t零售价(元)\t库存数量\n");
    printf("------------------------------------------------------------\n");

    // 循环调用打印函数，输出全部商品信息
    for (i = 0; i < 4; i++) {
        printGoods(goods[i]);
    }

    return 0;
}