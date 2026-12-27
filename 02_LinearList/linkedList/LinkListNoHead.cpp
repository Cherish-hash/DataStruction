#include <stdio.h>
#include <stdlib.h>
typedef struct Node
{
    int data;
    struct Node *next;
} Node;
// 初始化空链表（无参）
Node *initLinkedList()
{
    return NULL;
}
// 初始化链表（有参，用数组）
Node *initLinkedListWithArray(int *arr, int length)
{
    Node *head = NULL;
    Node *tail = NULL;
    for (int i = 0; i < length; i++)
    {
        Node *newNode = (Node *)malloc(sizeof(Node));
        newNode->data = arr[i];
        newNode->next = NULL;
        if (head == NULL)
        {
            head = newNode;
        }
        else
        {
            tail->next = newNode;
        }
        tail = newNode;
    }
    return head;
}
// 求链表长度
int getLength(Node *head)
{
    int length = 0;
    Node *current = head;
    while (current != NULL)
    {
        length++;
        current = current->next;
    }
    return length;
}
// 按位置查找元素
Node *getNodeByIndex(Node *head, int index)
{
    if (index <= 0)
        return NULL;
    Node *p = head;
    int i = 1;
    while (p != NULL && i < index)
    {
        p = p->next;
        i++;
    }
    return p; //
}
// 按值查找元素
int findByValue(Node *head, int value)
{
    Node *p = head;
    while (p != NULL)
    {
        if (p->data == value)
        {
            return 1;
        }
        p = p->next;
    }
    return 0; // 未找到
}
// 在指定位置插入元素
Node *insertNode(Node *head, int index, int data)
{
    if (index <= 0 || index > getLength(head) + 1)
        return NULL;

    Node *p = (Node *)malloc(sizeof(Node));
    p->data = data;
    if (index == 1)
    {
        p->next = head;
        return p;
    }
    Node *current = head;
    int i = 1;
    while (current != NULL && i < index - 1)
    {
        // 找到插入位置的前一个
        current = current->next;
        i++;
    }
    if (current == NULL)
    {
        free(p);
        return NULL;
    }

    p->next = current->next;
    current->next = p;
    return head;
}
// 删除指定位置的元素
Node *deleteNode(Node *head, int index)
{
    if (head == NULL)
        return NULL;
    if (index <= 0 || index > getLength(head))
        return NULL;
    if (index == 1)
    {
        // 只要把头往后移就行
        Node *t = head;
        head = head->next;
        free(t);
        return head;
    }
    Node *current = head;
    int i = 1;
    while (current != NULL && i < index - 1)
    {
        current = current->next;
        i++;
    }
    if (current == NULL || current->next == NULL)
        return NULL; // current->next 指向待删除元素

    Node *p = current->next;
    current->next = p->next;
    free(p);
    return head;
}
// 遍历单链表
void traverseLinkedList(Node *head)
{
    Node *current = head;
    while (current != NULL)
    {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}
// 合并两个链表
Node *mergeLinkedLists(Node *head1, Node *head2)
{
    //第一个链表首为空，那么直接返回第二个链表
    if (head1 == NULL) return head2;
    if (head2 == NULL) return head1;
    Node *p = head1;
    while (p->next != NULL)
    {
        p = p->next;
    }
    p->next = head2;
    return head1;
}
// 销毁单链表
void destroyLinkedList(Node *head)
{
    Node *current = head;
    while (current != NULL)
    {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
}
// 主函数测试
int main()
{
    printf("=== 单链表测试程序 ===\n\n");
    // 1. 测试初始化函数
    printf("1. 测试初始化函数:\n");
    Node *emptyList = initLinkedList();
    printf("空链表初始化成功\n");
    int arr1[] = {1, 3, 5, 7, 9};
    int arr2[] = {2, 4, 6, 8, 10};
    Node *list1 = initLinkedListWithArray(arr1, 5);
    Node *list2 = initLinkedListWithArray(arr2, 5);
    printf("链表 1: ");
    traverseLinkedList(list1);
    printf("链表 2: ");
    traverseLinkedList(list2);
    printf("\n");
    // 2. 测试长度函数
    printf("2. 测试长度函数:\n");
    printf("list1长度为：%d\n", getLength(list1));
    printf("list2长度为：%d\n", getLength(list2));
    // 3. 测试按位置查找
    printf("3. 测试按位置查找:\n");
    Node *p1 = getNodeByIndex(list1, 4);
    Node *p2 = getNodeByIndex(list2, 1);
    printf("list1中查找位置为4的元素:%d\n", p1->data);
    printf("list2中查找位置为1的元素:%d\n", p2->data);
    // 4. 测试按值查找
    printf("4. 测试按值查找:\n");
    printf("在list1中查找值为89，找到结果：%d\n",findByValue(list1,89));
    printf("在list1中查找值为2，找到结果：%d\n",findByValue(list2,2));
    // 5. 测试插入操作
    printf("5. 测试插入操作:\n");
    printf("在list1位置为4的位置插入元素999\n");
    list1 = insertNode(list1,4,999);
    printf("插入后的结果为：");
    traverseLinkedList(list1);
    // 6. 测试删除操作
    printf("6. 测试删除操作:\n");
    printf("在list2中删除位置为1的元素\n");
    list2 = deleteNode(list2, 1);
    printf("删除后的结果为：");
    traverseLinkedList(list2);
    // 7. 测试合并操作
    printf("7. 测试合并操作:\n");
    Node *newHead = mergeLinkedLists(list1,list2);
    list1 = NULL;
    list2 = NULL;
    traverseLinkedList(newHead);
    // 测试空链表的各种操作
    printf("8. 空链表操作测试:\n");
    printf("空链表删除第三个位置元素操作");
    Node *del = deleteNode(emptyList,3);
    printf("结果为：");
    traverseLinkedList(del);
    printf("空链表查找值为2元素：%d\n",findByValue(emptyList,2));
   
    printf("空链表查找位置为3的元素:");
    traverseLinkedList(getNodeByIndex(emptyList,2));
    emptyList = insertNode(emptyList,1,8989);
    printf("空链表在第一个位置插入元素8989:\n");
    printf("结果为：");
    traverseLinkedList(emptyList);
    
    // 清理内存
    printf("9. 清理内存:\n");
    destroyLinkedList(emptyList);
    destroyLinkedList(newHead);
    printf("所有链表内存已释放\n");
    printf("\n=== 测试完成 ===\n");
    return 0;
}