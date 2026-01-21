#include <iostream>
#include <thread>
#include <string>
#include <chrono>

// Function that takes an int and a string reference
void f(int i, std::string const& s)
{
    // Simulate some work
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "Thread function called with: i=" << i << ", s=" << s << "\n";
}

void not_oops(int some_param)
{
    char buffer[1024];
    sprintf(buffer, "%i", some_param);
    
    // SOLUTION: Cast to std::string BEFORE passing to thread constructor
    // This ensures the string is constructed while buffer is still valid
    std::thread t(f, 3, std::string(buffer));
    
    // Now it's safe to detach - the std::string has already been created
    // and copied into the thread's internal storage
    t.detach();
    
    // Function exits here, buffer goes out of scope
    // But that's OK - the thread has a std::string copy, not a pointer to buffer
}

int main()
{
    std::cout << "Calling not_oops() - this is SAFE\n";
    not_oops(42);
    
    // Give the detached thread time to complete
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    
    std::cout << "Main thread completed\n";
    
    return 0;
}

/*
This example demonstrates the CORRECT way to pass a buffer to a thread.
Solution:
- Cast buffer to std::string BEFORE passing to std::thread constructor
- std::string(buffer) creates the string object immediately
- The string is copied into the thread's internal storage
- When buffer goes out of scope, it doesn't matter
- The thread has its own std::string copy

Key insight:
std::thread constructor copies supplied values AS-IS without converting.
By explicitly creating std::string(buffer), we force the conversion to happen
immediately in the current thread's context, while buffer is still valid.

This is the safe pattern for passing arguments that reference local variables.
*/
