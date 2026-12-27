#include <iostream>
using namespace std;

typedef int ElemType;

typedef struct STable
{
    ElemType *data;
    int length;
} STable;
// 只适合关键字有序的顺序表
int BinarySearch(STable T, int key)
{
    int low = 0, high = T.length - 1;
    int mid;
    while (low <= high)
    {
        mid = (low + high) / 2;
        if (T.data[mid] == key)
            return mid;
        else if (T.data[mid] > key)
        {
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
}