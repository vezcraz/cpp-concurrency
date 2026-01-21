#include <iostream>
#include <thread>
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
          
void hello()
{
    std::cout<<"Hello Concurrent World\n";
    throw std::runtime_error("error in hello");
}

void f() {
    int some_local_state=0;
    func my_func(some_local_state);
    std::thread t(my_func);
    try
    {
        hello();
    }
    catch(...)
    {
        t.join();
        throw;
    }
    t.join();
}

int main()
{
    try {
        f();
    }
    catch(const std::exception& e) {
        std::cout << "Caught exception: " << e.what() << "\n";
    }
    return 0;
}

/*
This code is fine. But as we can see the thread management code clutters the function f().
In the next example, we will see how to use a thread guard to manage this more clean
ly.
*/

