#include <thread>
#include <iostream>
class background_task
{
public:
    void operator()() const
    {
        std::cout<<"hello";
    }
};

int main() {
    std::thread my_thread((background_task()));  // ✅ Extra parentheses to avoid most vexing parse
    my_thread.join();
    //or
    // std::thread my_thread{background_task()}; // ✅ Using braces also works
    // or 
    // background_task task;
    // std::thread my_thread(task); // ✅ Using a named object also works
    
}