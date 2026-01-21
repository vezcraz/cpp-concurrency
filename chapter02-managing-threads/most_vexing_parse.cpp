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
    std::thread my_thread(background_task());  // ⚠️ 
    // my_thread.join();
}
/*
This doesn't work because my_thread is being interpreted as a function declaration, not as an object instantiation.
It treats it as if the my_thread function is taking a parameter of type "pointer to  background_task function"

Think about it this way:

->You can define a function declaration like -
void my_function(double); // function taking a double parameter

->You are also allowed to do -
void my_function(int()); // function taking a parameter of type "pointer to function returning int"

That's how the compiler interprets the line with std::thread my_thread(background_task());
*/