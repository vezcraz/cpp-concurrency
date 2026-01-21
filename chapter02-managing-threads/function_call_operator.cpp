#include <iostream>

class Adder {
    int x;
public:
    Adder(int val) : x(val) {}
    int operator()(int y) const { return x + y; }
};

int main() {
    Adder add5(5);
    std::cout << add5(3) << "\n"; // prints 8
}

// This is very useful for creating functors that can maintain state.
// In this example, the Adder class stores a value and adds it to the argument
// Normally, functions would need a global var to maintain state, but functors can encapsulate state within objects.