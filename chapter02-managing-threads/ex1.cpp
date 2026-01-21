#include<iostream>
#include<thread>

void func() {
    std::cout<< "worker running"<<std::endl;
}

int main()
{
    std::thread t(func);
    std::thread new_thread = std::move(t);
    if(t.joinable()) {
        t.join();
    } else {
        std::cout<<"t is not joinable"<<std::endl;
    }

    if(new_thread.joinable()) {
        new_thread.join();
    }

}