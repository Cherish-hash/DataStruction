#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100 // 栈的最大容量

// 顺序栈的结构体定义
typedef struct
{
    int data[MAX_SIZE]; // 存储数据元素的一维数组
    int top;            // 栈顶指针
} Stack;

void initStack(Stack *stack)
{
    // 初始化栈顶指针为 -1，表示栈为空
    stack->top = -1;
}
bool isEmpty(Stack *stack)
{
    // 栈顶指针为 -1 表示栈为空
    return stack->top == -1;
}

bool isFull(Stack *stack)
{
    // 栈顶指针等于最大容量 - 1 表示栈满
    return stack->top == MAX_SIZE - 1;
}
bool push(Stack *stack, int element)
{
    // 判断栈是否已满
    if (isFull(stack)) return false;
    // 栈顶指针加1，插入新元素
    stack->data[++stack->top] = element;
    return true;
}

bool pop(Stack *stack, int *element)
{
    // 判断栈是否为空
    if (isEmpty(stack)) return false;
    // 取出栈顶元素，栈顶指针减1
    *element = stack->data[stack->top--];
    return true;
}

bool peek(Stack *stack, int *element)
{
    // 判断栈是否为空
    if (isEmpty(stack)) return false;
    // 读取栈顶元素，不修改栈顶指针
    *element = stack->data[stack->top];
    return true;
}

void destroyStack(Stack *stack)
{
    // 将栈顶指针设置为 -1，即清空栈
    stack->top = -1;
}

int main()
{
    Stack stack;
    int element;

    // 初始化栈
    initStack(&stack);

    // 入栈操作
    for (int i = 1; i <= 5; i++)
    {
        if (push(&stack, i))
        {
            printf("元素 %d 入栈成功\n", i);
        }
    }

    // 读取栈顶元素
    if (peek(&stack, &element))
    {
        printf("栈顶元素: %d\n", element);
    }

    // 判定栈是否为空或满
    if (isEmpty(&stack))
    {
        printf("栈为空\n");
    }
    else if (isFull(&stack))
    {
        printf("栈已满\n");
    }
    else
    {
        printf("栈不为空，也不满\n");
    }

    // 出栈操作
    while (!isEmpty(&stack))
    {
        if (pop(&stack, &element))
        {
            printf("元素 %d 出栈\n", element);
        }
    }

    // 销毁栈
    destroyStack(&stack);
    if (isEmpty(&stack))
    {
        printf("栈已清空\n");
    }

    return 0;
}
