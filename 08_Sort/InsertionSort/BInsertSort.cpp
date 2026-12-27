#include <iostream>
using namespace std;

typedef int ElemType;

typedef struct {
    ElemType *data;
    int length;
}SqTable;

// 带哨兵版
void BInsertSort(SqTable &T) {
    for (int i = 2; i <= T.length; i++) {
        if (T.data[i] < T.data[i-1]) {
            T.data[0] = T.data[i];   // data[0] 哨兵
            int low = 1, high = T.length - 1;
            // 利用二分查找找到待插入位置
            while (low <= high) {
                int mid = (low + high) /2;
                if (T.data[mid] >= T.data[0]) {
                    high = mid -1;
                }
                else {
                    low = mid + 1;
                }
            }
            // 此时查找结束后，结束状态为high+1=low,  low所对应的位置即为该插入的位置
            // 循环移动
            for (int j = i - 1; j >= low; j--) {
                T.data[j+1] = T.data[j];
            }
            T.data[low] = T.data[0];
        }
    }
}

int main() {
    int n;
    cout << "数据个数n：" << endl;
    cin >>n;
    SqTable T;
    T.length =n;
    T.data = (int *) malloc(sizeof(int) * (n+1));
    for (int i = 1; i <= n; i++) { // 将T.data[0]留给哨兵
        cin >> T.data[i];
    }
    BInsertSort(T);
    for (int i = 1; i <= n; i++) {
        cout << T.data[i] << " ";
    }
    free(T.data);
    cout << endl;
}
