#include <iostream>
#include <thread>
#include <string>

// Function that takes an int and a string reference
void f(int i, std::string const& s)
{
    std::cout << "Thread function called with: i=" << i << ", s=" << s << "\n";
}

void basic()
{
    // Arguments are copied into internal storage and passed as rvalues
    // The string literal "hello" is passed as char const* and converted to std::string
    // in the context of the new thread
    std::thread t(f, 3, "hello");
    
    t.detach();
    
    std::cout << "Main thread completed\n";
    // "hello" string literal was safely converted and kept as a temp copied object in the new thread's context
}
int main()
{
    basic();
    // Give the detached thread time to complete
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    return 0;
}
/*
This example demonstrates basic argument passing to a thread function.
Key points:
- Arguments are copied into internal storage
- The string literal "hello" is passed as char const* 
- Conversion to std::string happens in the new thread's context
- Even though f() expects const std::string&, the conversion happens automatically
*/
