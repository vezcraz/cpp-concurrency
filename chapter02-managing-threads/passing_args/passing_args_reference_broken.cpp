#include <iostream>
#include <thread>
#include <string>

// Function that expects a reference to modify the string
void modify_string(int id, std::string& str)
{
    str = "Modified by thread " + std::to_string(id);
    std::cout << "Inside thread: " << str << "\n";
}

// This version won't compile!
void broken_example()
{
    std::string my_string = "original";
    
    // ERROR: This won't compile!
    // std::thread copies arguments and passes them as rvalues
    // You can't pass an rvalue to a function expecting a non-const reference
    std::thread t(modify_string, 42, my_string);
    
    t.join();
    std::cout << "After thread: " << my_string << "\n";
}

int main()
{
    std::cout << "=== Broken version - won't compile ===\n";
    broken_example();
    
    return 0;
}

/*
This example demonstrates code that WILL NOT COMPILE.

Problem:
- modify_string expects std::string& (a non-const reference)
- std::thread constructor copies all arguments into internal storage
- Copied arguments are passed as rvalues (temporaries) to the function
- You can't bind an rvalue to a non-const reference parameter
  (just like you can't do: int& x = 5;)
- Therefore, this won't compile:
    std::thread t(modify_string, 42, my_string);

Compilation error you'll see:
"cannot bind non-const lvalue reference of type 'std::string&' to an rvalue of type 'std::string'"

The solution is in passing_args_reference.cpp - use std::ref(my_string)
*/
