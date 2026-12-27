// 放一个计数器 size。每次进站 size+1，每次出站 size-1。
// 不浪费空间

#include <iostream>
#define MaxSize 10

typedef int ElemType;
typedef struct Queue
{
    ElemType data[MaxSize];
    int front, rear;
    int size;
} Queue;

void initQueue(Queue &Q)
{
    Q.front = Q.rear = 0;
    Q.size = 0;
}

bool enQueue(Queue &Q, ElemType x)
{
    // 入队前应该先判满
    if (Q.size == MaxSize)
        return false;
    Q.data[Q.rear] = x;
    Q.rear = (Q.rear + 1) % MaxSize;
    Q.size++;
    return true;
}

bool deQueue(Queue &Q, ElemType &x)
{
    // 判空
    if (Q.size == 0)
        return false;
    x = Q.data[Q.front];
    Q.front = (Q.front + 1) % MaxSize;
    Q.size--;
    return true;
}
