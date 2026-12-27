#include <iostream>
typedef int ElemType;
typedef struct LinkNode
{
    ElemType data;
    struct LinkNode *next;
} LinkNode;

// 队列的头指针和尾指针
typedef struct LinkQueue
{
    LinkNode *front, *rear;
} LinkQueue;

// Q 
//  ┌───────┐
//  │ front │──────────┐
//  ├───────┤          │
//  │ rear  │──┐       │
//  └───────┘  │       ▼
//             │  ┌─────────┐            ┌─────────┐
//             │  │ 头结点  │            │ data: 10│
//             │  │ data: / │            │ next: ─┼─> NULL
//             │  │ next: ─┼───────────> └─────────┘
//             │  └─────────┘             ▲
//             └──────────────────────────┘
// 【管理层】(LinkQueue 面板)         【打工层】(LinkNode 数据链)
//  专门负责发号施令，管理宏观状态         专门负责干苦力，存储每一个具体数据
 
//    ┌───────────────┐
//    │ 队列       Q  │
//    ├───────────────┤           ┌─────────┐   ┌─────────┐
//    │ front (头指针) │ ───────> │ data: / │──>│ data: 10│
//    │ rear  (尾指针) │ ──┐      └─────────┘   └─────────┘
//    │               │   │                     ▲
//    └───────────────┘   └─────────────────────┘
void initQueue(LinkQueue &Q)
{ // 1. 动态分配一个头结点，让 front 和 rear 都指向它
    Q.front = Q.rear = (LinkNode *)malloc(sizeof(LinkNode));
    // 2. 此时队列里没有有效数据，所以头结点的 next 必须置空
    Q.front->next = NULL;
}

//入队操作
void enQueue(LinkQueue &Q, ElemType x)
{
    // 开辟新空间，用指针指向这
    LinkNode *s = (LinkNode *)malloc(sizeof(LinkNode));
    s->data = x;
    s->next = NULL;
    Q.rear->next = s;
    Q.rear = s;
}

// 出队
bool deQueue(LinkQueue &Q, ElemType &x)
{
    // 先判断队列是否为空
    if (Q.front == Q.rear)
        return false;
    // 则采用头删
    LinkNode *p = Q.front->next; // 头结点指向的下一个结点
    x = p->data;
    Q.front->next = p->next;
    if (Q.rear == p)
        Q.rear = Q.front;
    
    free(p);
    return true;
}

// 销毁队列（释放所有数据结点和头结点）
void destroyQueue(LinkQueue &Q)
{
    LinkNode *p = Q.front;
    while (p != NULL)
    {
        LinkNode *temp = p;
        p = p->next;
        free(temp);
    }
    Q.front = Q.rear = NULL;
}  


