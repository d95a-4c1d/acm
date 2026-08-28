#include <iostream>

template<typename T>
struct my_ptr
{
    T *ptr;

    ~my_ptr()
    {
        delete ptr;
    }
};



struct proc
{
    const unsigned pid;

    // ...

    proc(unsigned pid) : pid(pid) {}
};