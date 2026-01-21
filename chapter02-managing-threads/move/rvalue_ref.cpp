#include<iostream>
using namespace std;

int main()
{
    int x = 10, y = 20;
    int&& rref = x + y; // This is allowed: rref is an rvalue reference initialized with an rvalue (30)
    cout<< &rref << endl; // prints address of rref

    // int &&rref2 = x; // Error: cannot bind rvalue reference to lvalue (x is an lvalue)

    cout<< &x << endl; // prints address of x
    int &&rref3 = move(x); // Allowed: move(x) is an rvalue
    cout<< x << " " << &rref3 << " "<< &x <<endl; // prints address of rref3
    rref3 = 50; // modifies x through rref3
    cout<<"x: " << x << ", rref3: " << rref3 << endl;

    
    return 0;
}

// rvalue references can only be initialized with rvalues (temporaries).
// You cannot bind an rvalue reference to an lvalue (a named variable).
// The std::move() function is used to cast an lvalue to an rvalue,