#include<iostream>
using namespace std;
typedef int ElemType;
typedef struct {
    ElemType *data;
    int length;
}SqTable;

void Merge(SqTable &T, ElemType B[], int low, int mid, int high) {
    int i, j, k;
    // 先将T中的数据复制到B中
    for (int k = low; k <= high; k++) {
        B[k] = T.data[k];
    }
    // 修改T中的值，成递增序列
    for (i = low, j = mid + 1, k = low; i <= mid && j <= high; k++) {
        // 选取i,j 对应值中最小的放入T[k]
        if (B[i] <= B[j]) { // 相等时优先放i,保持稳定性
            T.data[k] = B[i++];
        } 
        else {
            T.data[k] = B[j++];
        }
    }
    // 当两个序列中较短的结束时，直接将还为结束的序列加入
    // 有且仅有一条执行
    while (i <= mid) T.data[k++] = B[i++];
    while (j <= high) T.data[k++] = B[j++];
}

void MergeSort(SqTable &T, ElemType B[],int low, int high) {
    int mid;
    if (low < high) {
        mid = (low + high) / 2;
        MergeSort(T, B, low, mid);
        MergeSort(T,B,mid + 1, high);
        Merge(T,B,low, mid, high);
    }
    

}

int main() {
    cout << "数据个数：" << endl;
    int n;
    cin >> n;
    SqTable T;
    T.length = n;
    T.data = (ElemType *)malloc(sizeof(ElemType) * n);
    for (int i = 0; i < n; i++) {
        cin >> T.data[i];
    }
    // 创建辅助数组B;
    ElemType *B = (ElemType *)malloc(n*sizeof(ElemType));
    MergeSort(T,B,0, T.length - 1);
    for (int i = 0; i < n; i++) {
        cout << T.data[i] << " ";
    }
    cout << endl;
    free(T.data);
    free(B);
    return 0;
}
