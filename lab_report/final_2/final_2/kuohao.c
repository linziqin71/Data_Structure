#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAXSIZE 100

typedef struct {
    char data[MAXSIZE];
    int top;
} SqStack;

void InitStack(SqStack* s)
{
    s->top = -1;
}

int StackEmpty(const SqStack* s)
{
    return s->top == -1;
}

int Push(SqStack* s, char c)
{
    if (s->top == MAXSIZE - 1)
        return 0;
    s->data[++s->top] = c;
    return 1;
}

char Pop(SqStack* s)
{
    if (StackEmpty(s))
        return '#';
    return s->data[s->top--];
}

int Match(const char* str);

// 第一问：输入 :stack 后，逐条读取操作
void TestStack(void)
{
    SqStack s;
    char cmd[16], c;
    InitStack(&s);

    while (scanf("%15s", cmd) == 1) {
        if (strcmp(cmd, "init") == 0) {
            InitStack(&s);
        }
        else if (strcmp(cmd, "empty") == 0) {
            printf("%d\n", StackEmpty(&s));
        }
        else if (strcmp(cmd, "push") == 0) {
            if (scanf(" %c", &c) != 1)
                return;
            if (!Push(&s, c))
                puts("F");
        }
        else if (strcmp(cmd, "repeat") == 0) {
            // 按输入的次数连续入栈，首次栈满失败后停止
            int n;
            if (scanf("%d %c", &n, &c) != 2)
                return;
            for (int i = 0; i < n; ++i) {
                if (!Push(&s, c)) {
                    puts("F");
                    break;
                }
            }
        }
        else if (strcmp(cmd, "match") == 0) {
            char expr[MAXSIZE + 1];
            if (scanf("%100s", expr) != 1)
                return;
            puts(Match(expr) ? "YES" : "NO");
        }
        else if (strcmp(cmd, "pop") == 0) {
            printf("%c\n", Pop(&s));
        }
        else if (strcmp(cmd, "exit") == 0) {
            return;
        }
    }
}

// 第二问：匹配时不打印中间操作
int Match(const char* str)
{
    SqStack s;
    InitStack(&s);

    for (int i = 0; str[i] != '\0'; i++) {
        char c = str[i];
        if (c == '(' || c == '[' || c == '{') {
            if (!Push(&s, c))
                return 0;
        }
        else if (c == ')' || c == ']' || c == '}') {
            if (StackEmpty(&s))
                return 0;
            char x = Pop(&s);
            if ((c == ')' && x != '(') ||
                (c == ']' && x != '[') ||
                (c == '}' && x != '{'))
                return 0;
        }
    }
    return StackEmpty(&s);
}

int main(void)
{
    char str[MAXSIZE + 1];
    if (scanf("%100s", str) != 1)
        return 1;

    if (strcmp(str, ":stack") == 0)
        TestStack();
    else
        puts(Match(str) ? "YES" : "NO");

    return 0;
}
