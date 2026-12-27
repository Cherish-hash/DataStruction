#include <iostream>
using namespace std;

typedef struct {
    int *data;
    int length;
}STable;

void BubbleSort(STable &T) {
    bool flag = false;
    for (int i = 0; i < T.length; i++) {
        for (int j = 0;j < T.length - i - 1; j++) {
            if (T.data[j] > T.data[j + 1]) {
                int temp = T.data[j];
                T.data[j] = T.data[j+ 1];
                T.data[j+1] = temp;
                flag = true;
            }
        }
        if (!flag) break;
    }
}

int main() {
    int n;
    cout << "数据个数n：" << endl;
    cin >>n;
    STable T;
    T.length =n;
    T.data = (int *) malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) {
        cin >> T.data[i];
    }
    BubbleSort(T);
    for (int i = 0; i < n; i++) {
        cout << T.data[i] << " ";
    }
    cout << endl;
    free(T.data);
    T.data = NULL;
    return 0;
}