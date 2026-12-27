#include <iostream>

typedef struct {
    int *data;
    int length;
}Sqdata;

int SqSearch(Sqdata A, int e) {
    A.data[0] = e;
    int i;
    for (i = A.length; A.data[i] != e; i--);
    return i;
}

int main() {
}