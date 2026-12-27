#include <iostream>
using namespace std;
typedef int ElemType;

void InsertSort(ElemType A[], int len)// A[0~len-1]
{ 
    for (int i = 1; i < len; i++)
    {
        if (A[i] < A[i - 1])
        { // 递增排序
            ElemType temp = A[i];
            int j;
            for (j = i - 1; j >= 0 && temp < A[j]; j--)
            {
                A[j + 1] = A[j];
            }
            A[j + 1] = temp;
        }
    }
}

// 带哨兵版
void InsertSort2(ElemType A[], int len)
{   
    int i,j;
    for (i = 2; i <= len; i++)
    {
        if (A[i] < A[i - 1])
        {
            A[0] = A[i];
            for ( j = i - 1; A[j] > A[0]; j--) {
                A[j + 1] = A[j];
            }
            A[j + 1] = A[0];
        }
    }
}