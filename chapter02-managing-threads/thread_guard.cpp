#include <iostream>
#include <thread>
#include <fstream>

class func
{
    int& i;
public:
    func(int& i_):i(i_){}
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

class thread_guard
{
    std::thread& t;
public:
    explicit thread_guard(std::thread& t_): t(t_) {} // This is basically a thread_guard constructor. 
    // But we need to initialize the member reference t with the parameter t_ as soon as the object is created. 
    // Any reference has to be initialized when it is created by binding it to an existing variable. 
    
    //destructor
    ~thread_guard()
    {
        // By default, the destructor is implemented to call std::terminate() if an exception is thrown during stack unwinding.
        // std::terminate() will end the program as in the whole process along with all threads immediately.
        // So we need to ensure that join() or detach() is called (only if the thread is joinable)
        if(t.joinable())
        {
            t.join();
        }
    }
    thread_guard(thread_guard const&)=delete; // This is a deleted copy constructor to prevent copying
    thread_guard& operator=(thread_guard const&)=delete; // This is a deleted copy assignment operator to prevent copying
};

void hello()
{
    std::cout<<"Hello Concurrent World\n";
    throw std::runtime_error("error in hello");
}

void f()
{
    int some_local_state=0;
    func my_func(some_local_state);
    std::thread t(my_func);
    thread_guard g(t);  // RAII - will call join() in destructor, even if exception is thrown
    hello();  // No try-catch needed! thread_guard handles cleanup automatically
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
This code demonstrates the thread_guard RAII pattern.
Notice how much cleaner f() is compared to no_thread_guard.cpp:
- No try-catch block needed
- No duplicate t.join() calls
- The thread_guard destructor automatically joins the thread when f() exits,
  whether normally or due to an exception.
*/