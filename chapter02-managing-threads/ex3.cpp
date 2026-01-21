#include<iostream>
#include<thread>

class j_thread {
    std::thread t;
public:
    j_thread() noexcept;

    template<typename F, typename ... Args>
    explicit j_thread(F&& f, Args&& ...args ) {
        //forward the values to t
        t(std::forward<F>(f), std::forward<Args>(args)...);
    } 

    j_thread(std::thread _t) {
        t = std::move(_t);
    }

    //copy
    j_thread(j_thread& jt)=delete;

    //move
    j_thread(j_thread&& jt) {
        this->t = std::move(jt.t);    
    }

    //move assignment
    j_thread& operator=(j_thread&& jt) {
        if(this->joinable()){
            this->join();
        }
        this->t = std::move(jt.t);
        return *this;
    }

    bool joinable() {
        return t.joinable() ;
    }

    void join(){
        t.join();
        return;
    }

    



};