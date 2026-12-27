/*
作者：王腾锋
时间：2025年10月15日
说明：用于数据结构课程栈与队列的课程指导；该部分代码用于队列课程指导；
*/
#include <stdio.h>
#include <stdlib.h> // 为了使用 exit()

// --- 宏定义 ---
#define MAXSIZE 10 // 静态数组的容量（队列最大长度）
#define OK 1       // 布尔值定义OK
#define ERROR 0    // 布尔值定义ERROR
#define TRUE 1     // 布尔值定义TRUE
#define FALSE 0    // 布尔值定义FLASE

// --- 数据类型定义 ---
typedef int QElemType; // 假设队列元素类型为int，可按需修改
typedef int Status;    // 函数状态类型

// --- 顺序循环队列结构定义 ---
typedef struct
{
    QElemType data[MAXSIZE]; // 存储队列元素的静态数组
    int front;               // 队头指针（索引）
    int rear;                // 队尾指针（索引），指向队尾元素的下一个位置
} SqQueue;

/**
 * @brief 初始化一个顺序循环队列
 * @param Q 指向队列的指针
 * @return Status OK表示成功
 */
Status InitQueue(SqQueue *Q)
{
    if (!Q)
        return ERROR; // 检查指针有效性
    Q->front = 0;
    Q->rear = 0;
    printf("队列初始化成功！\n");
    return OK;
}

/**
 * @brief 销毁顺序队列（静态数组实现，实质上是重置）
 * @param Q 指向队列的指针
 * @return Status OK表示成功
 */
Status DestroyQueue(SqQueue *Q)
{
    if (!Q)
        return ERROR;
    Q->front = Q->rear = 0;
    return OK;
}

/**
 * @brief 检查队列是否为空
 * @param Q 队列
 * @return int TRUE为空，FALSE为非空
 */
int IsQueueEmpty(SqQueue Q)
{
    // 队头和队尾指针相遇，表示队列为空
    return Q.front == Q.rear ? TRUE : FALSE;
}

/**
 * @brief 检查队列是否已满
 * @param Q 队列
 * @return int TRUE为满，FALSE为未满
 */
int IsQueueFull(SqQueue Q)
{
    // 队尾指针的下一个位置是队头，表示队列已满
    // (Q.rear + 1) % MAXSIZE 是为了处理循环
    // 这种判断方式会牺牲数组中的一个存储空间
    if ((Q.rear + 1) % MAXSIZE == Q.front)
        return TRUE;
    return FALSE;
}

/**
 * @brief 元素入队（在队尾插入）
 * @param Q 指向队列的指针
 * @param e 待插入的元素
 * @return Status OK表示成功，ERROR表示队列已满
 */
Status EnQueue(SqQueue *Q, QElemType e)
{
    if (IsQueueFull(*Q) || !Q)
        return ERROR;
    Q->data[Q->rear] = e;
    Q->rear = (Q->rear + 1) % MAXSIZE;
    return OK;
}

/**
 * @brief 元素出队（在队头删除）
 * @param Q 指向队列的指针
 * @param e 用指针带回出队的元素值
 * @return Status OK表示成功，ERROR表示队列为空
 */
Status DeQueue(SqQueue *Q, QElemType *e)
{
    if (IsQueueEmpty(*Q) || !Q)
        return ERROR;
    *e = Q->data[Q->front];
    Q->front = (Q->front + 1) % MAXSIZE;
    return OK;
}

/**
 * @brief 读取队头元素（不删除）
 * @param Q 队列
 * @param e 用指针带回队头元素值
 * @return Status OK表示成功，ERROR表示队列为空
 */
Status GetHead(SqQueue Q, QElemType *e)
{
    if (IsQueueEmpty(Q))
        return ERROR;
    *e = Q.data[Q.front];
    return OK;
}

/**
 * @brief (辅助函数) 打印当前队列状态
 */
void PrintQueue(SqQueue Q)
{
    if (IsQueueEmpty(Q))
    {
        printf("当前队列：[ 空 ]\n");
        return;
    }
    printf("当前队列 (front=%d, rear=%d): [ ", Q.front, Q.rear);
    int i = Q.front;
    while (i != Q.rear)
    {
        printf("%d ", Q.data[i]);
        i = (i + 1) % MAXSIZE;
    }
    printf("]\n");
}

// --- 主函数：测试队列操作 ---
int main()
{
    SqQueue myQueue;
    QElemType e; // 用于接收出队或读取的元素

    // 1. 初始化
    InitQueue(&myQueue);

    // 2. 判空
    printf("队列是否为空? %s\n", IsQueueEmpty(myQueue) ? "是" : "否");

    // 3. 入队
    EnQueue(&myQueue, 10);
    EnQueue(&myQueue, 20);
    EnQueue(&myQueue, 30);
    PrintQueue(myQueue);

    // 4. 读取队头
    if (GetHead(myQueue, &e) == OK)
    {
        printf("当前队头元素是: %d\n", e);
    }
    PrintQueue(myQueue); // 验证队头元素未被删除

    // 5. 出队
    DeQueue(&myQueue, &e);
    printf("刚刚出队的元素是: %d\n", e);
    PrintQueue(myQueue);

    // 6. 再次入队 (测试循环)
    printf("\n--- 测试循环特性 ---\n");
    EnQueue(&myQueue, 40);
    EnQueue(&myQueue, 50);
    EnQueue(&myQueue, 60);
    EnQueue(&myQueue, 70);
    EnQueue(&myQueue, 80);
    EnQueue(&myQueue, 90);
    EnQueue(&myQueue, 100);
    PrintQueue(myQueue);

    // 7. 判满
    printf("队列是否已满? %s\n", IsQueueFull(myQueue) ? "是" : "否");

    // 8. 尝试入队 (队列已满)
    // 应该会失败
    printf("尝试入队元素110:%s\n", EnQueue(&myQueue, 110) ? "成功" : "失败");
    // 9. 出队 (测试循环)
    DeQueue(&myQueue, &e); // 此时 front 应该会移动
    printf("出队元素：%d\n", e);
    PrintQueue(myQueue);
    printf("队列是否已满? %s\n", IsQueueFull(myQueue) ? "是" : "否"); // 应该不再满了

    // 10. 再次入队 (此时应该成功了)

    printf("再次入队元素110：%s\n", EnQueue(&myQueue, 110) ? "成功" : "失败");
    PrintQueue(myQueue);

    // 11. 销毁队列
    DestroyQueue(&myQueue);
    PrintQueue(myQueue);
    printf("队列是否为空? %s\n", IsQueueEmpty(myQueue) ? "是" : "否");

    return 0;
}
