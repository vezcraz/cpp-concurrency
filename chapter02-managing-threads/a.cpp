#include<iostream>

int& f(int &a){
    int*x = &a;
    return *x;
}

int main()
{
    int &&a = 5;
    std::cout<<&a<<std::endl;
    return 0;
}