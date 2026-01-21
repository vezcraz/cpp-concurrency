#include <thread>
#include <iostream>
#include <fstream>
class func
{
    int& i;
public:
    func(int& i_):i(i_){} // This just assigns the value of i_ to the member reference i
    void operator()()
    {
        for(unsigned j=0;j<1000000;++j)
        {
                static std::ofstream file("output.txt");
                if (file.is_open()) {
                    file << (i + j) << std::endl;
                }
        }
    }
};

void oops()
{
    int some_local_state=0;
    func my_func(some_local_state); 
    std::thread my_thread(my_func);
    my_thread.detach();
    return;
}
int main()
{
    oops();
    std::cout<<"Main thread is going to sleep for 10 seconds to allow detached thread to run...\n";
    std::this_thread::sleep_for(std::chrono::seconds(3));
} 

/*
The thread is detached and may continue executing even after main() has returned.
This means my_func may try to access some_local_state after it has gone out of scope, leading to undefined behavior.
To fix this, ensure that any data accessed by the thread remains valid for the lifetime of the thread.
Running with address sanitizer catches the issue
*/