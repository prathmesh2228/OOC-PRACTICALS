#include <iostream>
using namespace std;

template <typename T>
void swapValues(T &a, T &b) {
    T temp = a;
    a = b;
    b = temp;
}

int main() {
    int x = 10, y = 20;
    double m = 1.5, n = 2.5;
    char c1 = 'A', c2 = 'B';

    cout << "Before swap: x = " << x << ", y = " << y << endl;
    swapValues(x, y);
    cout << "After swap: x = " << x << ", y = " << y << endl;

    cout << "\nBefore swap: m = " << m << ", n = " << n << endl;
    swapValues(m, n);
    cout << "After swap: m = " << m << ", n = " << n << endl;

    cout << "\nBefore swap: c1 = " << c1 << ", c2 = " << c2 << endl;
    swapValues(c1, c2);
    cout << "After swap: c1 = " << c1 << ", c2 = " << c2 << endl;

    return 0;
}