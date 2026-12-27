#include<stdio.h>
typedef int ElemType;
typedef struct LNode {
    ElemType data;
    struct LNode *next;
} LNode, *LinkedList;

int find(LinkedList list, int k) {
    if (list == NULL || k < 0) return 0; // 检查 k和list的合法

    // 将fast和slow指向头结点
    LNode *fast = list;
    LNode *slow = list;
    //先让fast走k步
    for(int i = 0; i < k;i++) {
        if (fast == NULL) return 0; //链表没有k那么长
        fast = fast->next;
    }
    if (fast == NULL) return 0; // 链表长度刚刚为k

    while (fast != NULL) {//同步移动直到fast为NULL；
        fast = fast->next;
        slow = slow->next;
    }
    printf("%d\n",slow->data);
    return 1;
}