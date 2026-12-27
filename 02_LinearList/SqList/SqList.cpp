// 这里顺序表练习基本操作
#include <iostream>
using namespace std;
typedef int ElemType;
# define InitSize 50
// 定义数据结构（动态分配）
typedef struct SqList {
    ElemType *data;
    int length; // 当前长度
    int MaxSize;
}SqList;

// 初始化顺序表
void InitList(SqList &L) {
    L.data = (ElemType *)malloc(sizeof(ElemType));
    L.length = 0;
    L.MaxSize = InitSize;
}

// 插入操作
// 规定 1 <= i <= L.length + 1;
bool InsertList(SqList &L,int i, ElemType e) { 
    // 检查i的合法性
    if (i < 1 || i > L.length + 1) return false;
    if (L.length >= L.MaxSize) return false;
    // 移动元素操作
    for (int j = L.length; j >= i; j--) {
        L.data[j] = L.data[j-1];
    }
    L.data[i-1] = e;
    L.length++;
    return true;
}

bool DeleteList(SqList &L, int i, ElemType &e) {
    // 同理
    if (i < 1 || i > L.length) return false;
    e = L.data[i-1];
    for (int j = i; j <= L.length ; j++) {
        L.data[j-1] = L.data[j];
    }
    L.length--;
    return true;
}