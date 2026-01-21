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

void oops(int some_param)
{
    char buffer[1024];
    sprintf(buffer, "%i", some_param);
    
    // DANGER: Passing pointer to local variable buffer
    // The pointer to buffer is passed, not the buffer content
    // It will start the conversion to std::string in the new thread, but if buffer goes out of scope first, it's a dangling pointer
    std::thread t(f, 3, buffer);
    
    // Detach means the thread runs independently
    t.detach();
    
    // Function exits here, buffer goes out of scope
    // But the thread might still be trying to convert buffer to std::string
    // This leads to undefined behavior!
}
// ⚠️  CRITICAL: buffer is destroyed here, but thread might still be using it! ⚠️
// This creates a DANGLING POINTER situation leading to UNDEFINED BEHAVIOR

int main()
{
    std::cout << "Calling oops() - this demonstrates UNDEFINED BEHAVIOR\n";
    oops(42);
    
    // Give the detached thread time to try to use the dangling pointer
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    
    std::cout << "Main thread completed\n";
    
    return 0;
}

/*
This example demonstrates DANGEROUS code with undefined behavior.
Problem:
- buffer is a local variable in oops()
- The pointer to buffer is passed to the thread constructor
- The thread is detached, so it runs independently
- oops() returns and buffer is destroyed
- The thread might try to convert buffer to std::string AFTER it's destroyed
- This is a dangling pointer - UNDEFINED BEHAVIOR!

The conversion from char const* to std::string happens too late,
after the buffer has already gone out of scope.

DO NOT use this pattern in real code!
*/
