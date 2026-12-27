#include <iostream>
#define MaxSize 10

typedef int ElemType;
typedef struct CQueue
{
    ElemType data[MaxSize];
    int front, rear;
} CQueue;

void initQueue(CQueue &Q)
{
    Q.front = Q.rear = 0;
}

bool isEmpty(CQueue Q)
{
    return Q.front == Q.rear;
}

bool EnQueue(CQueue &Q, ElemType x)
{
    // 首先入队之前应该判满 (牺牲一个)
    if ((Q.rear + 1) % MaxSize == Q.front)
        return false;
    
    Q.data[Q.rear] = x;
    Q.rear = (Q.rear + 1) % MaxSize;
    return true;
}

bool DeQueue(CQueue &Q, ElemType &x)
{
    // 首先应该判断是否为空
    if (isEmpty(Q)) return false;
    x = Q.data[Q.front];
    Q.front = (Q.front + 1) % MaxSize;
    return true;
}

// 获取队列长度
int getLength(CQueue Q) 
{
    return (Q.rear - Q.front + MaxSize) % MaxSize;
}