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

void yay()
{
    int some_local_state=0;
    func my_func(some_local_state); 
    std::thread my_thread(my_func);
    my_thread.join();
    return;
}
int main()
{
    yay();
} 