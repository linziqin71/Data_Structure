#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 定义二叉树节点结构体
typedef struct TreeNode {
    char val;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

// 全局索引，用于遍历输入字符串
int idx = 0;

// 根据先序遍历字符串构建二叉树
TreeNode* buildTree(char* str) {
    // 如果字符串结束或遇到空节点符号 '#'
    if (str[idx] == '\0' || str[idx] == '#') {
        idx++; // 跳过当前字符
        return NULL;
    }

    // 创建新节点
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    node->val = str[idx++];

    // 递归构建左右子树
    node->left = buildTree(str);
    node->right = buildTree(str);

    return node;
}

// 中序遍历并输出
void inorderTraversal(TreeNode* root) {
    if (root == NULL) {
        return;
    }
    inorderTraversal(root->left);
    // 题目要求每个字符后面都有一个空格
    printf("%c ", root->val);
    inorderTraversal(root->right);
}

// 释放二叉树内存（养成好习惯，虽然对于单次运行影响不大）
void freeTree(TreeNode* root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    char str[105]; // 题目说明长度不超过100

    // 循环读取多组测试数据
    while (scanf("%s", str) != EOF) {
        idx = 0; // 重置全局索引
        TreeNode* root = buildTree(str);

        inorderTraversal(root);
        printf("\n"); // 每组输出占一行

        freeTree(root); // 释放内存
    }

    return 0;
}