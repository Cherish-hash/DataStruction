// BF 朴素模式匹配算法

#include <iostream>

#define MAXLEN 255
typedef struct {
    char ch[MAXLEN + 1]; //默认下标从 1 开始
    int length;
} SString;

// 返回模式串 T 在主串 S 中首次出现的位置。没找到返回 -1。
int BruteForce(SString S, SString T)
{
    int i = 1, j = 1;
    while (i <= S.length && j <= T.length)
    {
        if (S.ch[i] == T.ch[j])
        {
            i++;
            j++;
        }
        else 
        {
            i = i - j + 2;
            j = 1;          
        }
    }
    if (j > T.length)   // 模式串长度大于S 的情况
    {
        return i - T.length;
    }
    else 
    {
        return -1;
    }
}