#include<iostream>
using namespace std;

int main() {
    int a = 10;
    int &ref = a; // reference to a. It is just another alias to a.
    ref = 20; // modifies a through ref
    cout<<"a: " << a << ", ref: " << ref << endl;

    int b = 30;
    int *x = &b; // pointer to b . Now x holds the address of b, and *x is a reference to b. So *x is an alias to b.
    *x = 40; // modifies b through pointer dereference
    cout<<"b: " << b << ", *x: " << *x << " x: " << x << endl;

    return 0;
}