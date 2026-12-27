#include <iostream>
using namespace std;
typedef int ElemType;

void InsertSort(ElemType A[], int len) // A[0~len-1]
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
    int i, j;
    for (i = 2; i <= len; i++)
    {
        if (A[i] < A[i - 1])
        {
            A[0] = A[i];
            for (j = i - 1; A[j] > A[0]; j--)
            {
                A[j + 1] = A[j];
            }
            A[j + 1] = A[0];
        }
    }
}

// 改成递减排序(哨兵)
// 将数组改为从大到小排序（要求保留稳定性)
void InsertSortDesc(ElemType A[], int len)
{
    int i, j;
    for (int i = 2; i <= len; i++)
    {
        if (A[i - 1] < A[i])
        {                // 递减
            A[0] = A[i]; // A[0] 为哨兵
            for (j = i - 1; A[j] < A[0]; j--)
            {
                A[j + 1] = A[j];
            }
            A[j + 1] = A[0];
        }
    }
}
// 只对部分区间排序
// 写一个 InsertSortRange(ElemType A[], int left, int right)，只对数组的闭区间 A[left..right] 做递增直接插入排序，区间外元素不动。
// （常见应用场景：快排/归并递归到小区间时改用插入排序优化。）
void InsertSortRange(ElemType A[], int left, int right,int n)
{
    int i, j, temp;
    for (i = left + 1; i <= right; i++)
    {
        if (A[i] < A[i - 1])
        {
            temp = A[i];
            for (j = i - 1; j >= left && A[j] > temp; j--)
            {
                A[j + 1] = A[j];
            }
            A[j + 1] = temp;
        }
    }
}

int main()
{
    int n;
    cin >> n;
    int *A = (int *)malloc(sizeof(int) * (n + 1));
    for (int i = 1; i <= n; i++)
    {
        cin >> A[i];
    }
    //InsertSortDesc(A, n);
    InsertSortRange(A,2,6,n); //区间排序
    for (int i = 1; i <= n; i++)
    {
        cout << A[i] << " ";
    }
    cout << endl;
}