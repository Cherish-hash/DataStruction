#include <iostream>
using namespace std;

typedef int ElemType;
// 堆排序（大根堆），仅适用于顺序存储的线性表
// 1.建堆

void HeapAdjust(ElemType A[], int k, int n){
    A[0] = A[k]; // 哨兵暂存
    // 调整以k为根的子树为大根堆
    for (int i = k * 2; i <= n; i *= 2) {
        // 此时i 为 k 的左孩子
        if(i < n && A[i] < A[i + 1])  i++;  // i指向左右孩子中大的那一个。当然如果i==n，说明没有右孩子
        if(A[0] >= A[i]) break;    
        else {                      // 不用交换，直接覆盖，因为A[0]哨兵暂存了原始A[k]
            A[k] = A[i];
            k = i;
        }
    }
    A[k] = A[0];
}

void BuildMaxHeap(ElemType A[], int n) {
    // 从最后一个分支结点到根节点
    for(int i = n / 2; i > 0; i--) {  //A[0] 为哨兵
        HeapAdjust(A, i, n);
    }
}

void HeapSort(ElemType A[], int len) {
    BuildMaxHeap(A,len);
    // 建堆完成后，再进行排序操作
    // 堆排序：首先将堆地元素与堆顶元素交换
    for(int i = len; i > 1; i--) {
        swap(A[i], A[1]);
        HeapAdjust(A,1,i-1);
    }
}

int main() {
    int n; 
    cout << "元素个数：" << endl;
    cin >> n;
    int *A = (int *)malloc((n+1)*sizeof(int));
    for (int i = 1; i <=n; i++) {
        cin >> A[i];
    }
    HeapSort(A, n);
    for (int i = 1; i<= n; i++) {
        cout << A[i] << " ";
    }
    cout <<endl;
    free(A);
    A = NULL;
    return 0;
}