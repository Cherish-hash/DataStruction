#include<iostream>
using namespace std;
typedef int ElemType;
typedef struct {
    ElemType *data;
    int length;
}SqTable;

// 快速排序只适用于顺序存储的线性表

// 划分
int Partition (SqTable &T, int low, int high) {
    ElemType pivot = T.data[low];
    while (low < high) { // 循环结束，low所指位置就是枢纽
        while(low < high && T.data[high] >= pivot) high--;
        T.data[low] = T.data[high];
        while(low < high && T.data[low] <= pivot) low++;
        T.data[high] = T.data[low];
    }
    T.data[low] = pivot;
    return low;
}

void QuickSort(SqTable &T, int low, int high) {
    if (low < high) {
        int pivotpos = Partition(T,low,high);
        QuickSort(T,low, pivotpos - 1);
        QuickSort(T,pivotpos + 1, high);
    }
}

int Partition2(ElemType A[], int low, int high) {
    ElemType pivot = A[low];
    while (low < high) {
        while(low < high && A[high] >= pivot) high--;
        A[low] = A[high];
        while(low < high && A[low] <= pivot) low++;
        A[high] = A[low];
    }
    A[low] = pivot;
    return low;
}

void QuickSort2(ElemType A[], int low , int high) {
    if (low < high) {
        ElemType pivotpos = Partition2(A, low, high);
        QuickSort2(A,low, pivotpos-1);
        QuickSort2(A,pivotpos+1, high);
    }
}

// 利用快速排序求解第k小的数
ElemType KthSmallest(ElemType A[], int low, int high, int targetpos) {
    // 下标为0~n-1，所以求第k小的，应为第k-1个 -> targetpos = k - 1;
    int pos = Partition2(A, low, high);
    if (pos == targetpos - 1) return A[targetpos-1];
    else if (pos < targetpos - 1)
    {
        return KthSmallest(A,pos + 1, high,targetpos);
    }
    else  return KthSmallest(A, low, pos - 1, targetpos);

}

int main() {
    cout << "数据个数：" << endl;
    int n;
    cin >> n;
    SqTable T;
    T.length = n;
    T.data = new int[n];
    for (int i =0 ; i < n; i++) {
        cin >> T.data[i];
    }
    QuickSort(T,0, T.length - 1);
    for (int i = 0; i < n; i++) {
        cout << T.data[i] << " ";
    }
    cout << endl;
    delete[] T.data;
    T.data = nullptr;
    return 0;
}