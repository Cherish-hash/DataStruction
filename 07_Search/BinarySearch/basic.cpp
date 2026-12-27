#include <iostream>

// 在有序数组中查找值为e的关键字，成功则返回其下标，失败返回-1

int BinarySearch(int A[],int len, int e) {
    int low = 0;
    int high = len-1;
    int mid;
    while (low <= high) {
        mid = (low + high) / 2;
        if (A[mid] > e) {
            high = mid -1;
        }
        else if (A[mid] < e) {
            low = mid + 1;
        }
        else {
            return mid;
        }
    }
    return -1;
}