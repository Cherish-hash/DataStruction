#include <iostream>

using namespace std;

// 适用性：顺序存储和链式存储的线性表
// 稳定性：不稳定排序
typedef int ElemType;
// 不用结构体写

void SelectSort(ElemType A[], int len) { 
    int i,j,temp;
    for (i = 0; i < len - 1; i++) {    //平均最坏交换n-1次
        int min = i;   // 递增序列
        for (j = i + 1; j < len; j++) {
            if (A[min] > A[j]) {
                min = j;
            }
        }
        if (min != i) {      //交换元素3次
            temp = A[i];
            A[i] = A[min];
            A[min] = temp;
        }
    }
    // 最多交换3(n-1)次元素
}

int main() {
    int n;
    cout << "数据个数：" << endl;
    cin >> n;
    int *A = new int[n];
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }
    SelectSort(A,n);
    for(int i = 0; i< n; i++) {
        cout << A[i] << " ";
    }
    cout << endl;
    delete[] A;
    A = nullptr;
    return 0;
}