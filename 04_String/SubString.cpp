#include <iostream>

#define MaxSize 255
typedef struct 
{
    char ch[MaxSize + 1]; // 从索引1开始存，0空闲
    int length;  // 当前实际长度
} SString;

bool SubString(SString &Sub, SString &S, int pos, int len)
{
    // 边界判断
    if (pos < 1 || pos > S.length || len < 0)
    {
        return false;
    }
    // 如果len > 可取长度
    if (S.length - pos + 1 < len)
    {
        return false;
    }

    for (int i = 1; i <= len; i++)
    {
        Sub.ch[i] = S.ch[pos + i - 1];
    }
    Sub.length = len;
    return true;
}



