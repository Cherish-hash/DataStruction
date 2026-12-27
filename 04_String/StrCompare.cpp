#include <iostream>

#define MaxSize 255
typedef struct 
{
    char ch[MaxSize + 1]; // 从索引1开始存，0空闲
    int length;  // 当前实际长度
} SString;

// 比较两个串的大小
// 返回值 >0 表示 S>T； <0 表示 S<T； ==0 表示 S==T

int StrCompare(SString S, SString T)
{
    for (int i = 1; i <= S.length && i <= T.length; i++)
    {
        if (S.ch[i] != T.ch[i])
        {
            return S.ch[i] - T.ch[i];
        }
    }
    // 如果正常结束，则说明可能包含关系, 就比长度
    return S.length - T.length;
}

