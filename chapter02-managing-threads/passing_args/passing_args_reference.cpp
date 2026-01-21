#include <iostream>
#include <thread>
#include <string>

// Function that expects a reference to modify the string
void modify_string(int id, std::string& str)
{
    str = "Modified by thread " + std::to_string(id);
    std::cout << "Inside thread: " << str << "\n";
}

// CORRECT version using std::ref
void correct_example()
{
    std::string my_string = "original";
    std::cout << "Before thread: " << my_string << "\n";
    
    // SOLUTION: Wrap the reference argument with std::ref
    // std::ref creates a reference wrapper that can be copied
    // and then unwrapped back to a reference in the thread
    std::thread t(modify_string, 42, std::ref(my_string));
    
    // Wait for thread to finish modifying the string
    t.join();
    
    // Now my_string has been updated by the thread
    std::cout << "After thread: " << my_string << "\n";
}

int main()
{
    std::cout << "=== Correct version using std::ref ===\n";
    correct_example();
    
    return 0;
}

/*
This example demonstrates the CORRECT way to pass arguments by reference to a thread function.

Solution:
- Use std::ref(my_string) to wrap the reference
- std::ref creates a std::reference_wrapper<std::string>
- This wrapper can be copied (unlike references)
- The wrapper is automatically unwrapped to a reference when passed to the function
- Now the thread can modify the original string object

Key insight:
std::thread needs to copy arguments (to store them), but you need a reference.
std::ref provides a copyable wrapper that acts as a reference.

Why is this needed?
- std::thread constructor copies all arguments into internal storage
- Copied arguments are passed as rvalues (temporaries) to the function
- You can't bind an rvalue to a non-const reference parameter
- std::ref solves this by providing a copyable reference wrapper

Similar to std::bind, if you're familiar with that.

See passing_args_reference_broken.cpp for the version that won't compile.
*/
