#include <iostream>
#include <thread>
#include <chrono>
#include <utility>

class joining_thread
{
    std::thread t;
public:
    // Default constructor
    joining_thread() noexcept=default;
    
    // We can create a thread like thread t(func, args...). We want to replicate that here.
    template<typename Callable,typename ... Args>
    explicit joining_thread(Callable&& func,Args&& ... args):
        t(std::forward<Callable>(func),std::forward<Args>(args)...)
    {}

    // Parameterized constructor to convert from std::thread
    explicit joining_thread(std::thread t_) noexcept:
        t(std::move(t_))
    {}

    // Move constructor
    joining_thread(joining_thread&& other) noexcept:
        t(std::move(other.t))
    {}

    // Move assignment operator overload
    joining_thread& operator=(joining_thread&& other) noexcept
    {
        if(joinable())
            join();
        t=std::move(other.t);
        return *this;
    }


    joining_thread& operator=(std::thread other) noexcept
    {
        if(joinable())
            join();
        t=std::move(other);
        return *this;
    }
    ~joining_thread() noexcept
    {
        if(joinable())
            join();
    }
    void swap(joining_thread& other) noexcept
    {
        t.swap(other.t);
    }
    std::thread::id get_id() const noexcept{
        return t.get_id();
    }
    bool joinable() const noexcept
    {
        return t.joinable();
    }
    void join()
    {
        t.join();
    }
    void detach()
    {
        t.detach();
    }
    std::thread& as_thread() noexcept
    {
        return t;
    }
    const std::thread& as_thread() const noexcept
    {
        return t;
    }
};

void do_work(int id)
{
    std::cout << "Thread " << id << " starting\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "Thread " << id << " finished\n";
}

int main()
{
    std::cout << "=== joining_thread demonstration ===\n\n";
    
    // Example 1: Direct construction
    std::cout << "1. Direct construction:\n";
    {
        joining_thread jt(do_work, 1);
        // No need to call join() - destructor does it automatically
    }
    std::cout << "Thread 1 joined automatically\n\n";
    
    // Example 2: Construction from std::thread
    std::cout << "2. From existing std::thread:\n";
    {
        std::thread t(do_work, 2);
        joining_thread jt(std::move(t));
        // Thread joined automatically when jt goes out of scope
    }
    std::cout << "Thread 2 joined automatically\n\n";
    
    // Example 3: Move assignment
    std::cout << "3. Move assignment:\n";
    {
        joining_thread jt1(do_work, 3);
        joining_thread jt2;
        jt2 = std::move(jt1); // Ownership transferred
        // Thread 3 joined when jt2 destructor runs
    }
    std::cout << "Thread 3 joined automatically\n\n";
    
    // Example 4: Lambda function
    std::cout << "4. With lambda:\n";
    {
        joining_thread jt([]() {
            std::cout << "Lambda thread running\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            std::cout << "Lambda thread done\n";
        });
    }
    std::cout << "Lambda thread joined automatically\n\n";
    
    // Example 5: Exception safety
    std::cout << "5. Exception safety:\n";
    try {
        joining_thread jt(do_work, 5);
        throw std::runtime_error("Exception thrown!");
        // Thread still gets joined due to RAII
    }
    catch(const std::exception& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }
    std::cout << "Thread 5 joined automatically despite exception\n";
    
    return 0;
}

/*
Key advantages of joining_thread over raw std::thread:

1. RAII: Automatic joining in destructor prevents std::terminate()
2. Exception-safe: Thread is joined even if exceptions are thrown
3. Movable: Can transfer ownership between objects
4. Safe assignment: Always joins existing thread before taking a new one
5. No manual join() needed: Cleaner, safer code

This eliminates the need for thread_guard and makes thread management foolproof.
*/