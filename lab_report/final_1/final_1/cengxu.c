#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#define MAX 50

typedef struct Node
{
    int data;
    struct Node* left, * right;
} Node;

int pre[MAX], in[MAX];
int pos = 0;
Node pool[MAX];

// 根据先序和中序构造二叉树
Node* Build(int l, int r)
{
    if (l > r)
        return NULL;

    Node* p = &pool[pos];
    p->data = pre[pos++];

    int k = l;

    while (k <= r && in[k] != p->data)
        k++;

    if (k > r)
        return NULL;

    p->left = Build(l, k - 1);
    p->right = Build(k + 1, r);

    return p;
}

// 后序遍历
void PostOrder(Node* p)
{
    if (p == NULL)
        return;

    PostOrder(p->left);
    PostOrder(p->right);

    printf("%d%c", p->data,
        p == pool ? '\n' : ' ');
}

// 层次遍历
void LevelOrder(Node* root)
{
    Node* q[MAX];
    int front = 0, rear = 0;

    if (root == NULL)
        return;

    q[rear++] = root;

    while (front < rear)
    {
        int end = rear;

        while (front < end)
        {
            Node* p = q[front++];

            printf("%d%c", p->data,
                front == end ? '\n' : ' ');

            if (p->left != NULL)
                q[rear++] = p->left;

            if (p->right != NULL)
                q[rear++] = p->right;
        }
    }
}

int main()
{
    int n;

    if (scanf("%d", &n) != 1 || n < 1 || n > MAX)
        return 1;

    for (int i = 0; i < n; i++)
        if (scanf("%d", &pre[i]) != 1)
            return 1;

    for (int i = 0; i < n; i++)
        if (scanf("%d", &in[i]) != 1)
            return 1;

    Node* root = Build(0, n - 1);

    PostOrder(root);

    LevelOrder(root);

    return 0;
}