#include <iostream>
using namespace std;

typedef int ElemType;
typedef struct LNode {
    ElemType data; // 数据域
    struct LNode *next; // 指针域
}LNode, *LinkList;

// 带头结点 初始化
bool InitLinkList(LinkList &L) {
    L = (LNode *)malloc(sizeof(LNode));
    L->next = NULL;
    return true;
}

// 插入结点操作

bool InsertList(LinkList &L, int i, ElemType e) {
    LNode *p = L;
    int j = 0;
    while(p != NULL && j < i - 1) {
        p = p->next;
        j++;
    }
    if (p==NULL) return false;
    // j = i -1;p此时到达前一个结点位置
    LNode *s = (LNode *)malloc(sizeof(LNode));
    s->data = e;
    s->next= p->next;
    p->next = s;
    return true;
}

// 删除结点操作

bool DeleteList(LinkList &L, int i, ElemType &e) {
    // 同样移动到i-1位置
    if (i < 1) return false;
    LNode *p = L;
    int j = 0;
    while (p != NULL && j < i - 1) {
        p = p->next;
        j++;
    }
    if (p== NULL || p->next == NULL) return false; // p->next为待删除结点
    LNode *q = p->next;
    e = q->data;
    p->next = q->next;
    free(q);
    return true;
}


// 求表长

int GetLength(LinkList L) {
    int len = 0;
    LNode *p = L;
    while(p->next!=NULL) {
        p = p->next;
        len++;
    }
    return len;
}

