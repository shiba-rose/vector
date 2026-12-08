#include <iostream>
#include "Capacitance.h"


struct A 
{
    A()
    {
        f();
    }

    ~A()
    {
        f();
    }
    virtual void f(){std::cout <<"A::f" << std::endl;}
};

struct B : public A
{
    B()
    {
        f();
    }

    virtual void f() override {std::cout <<"B::f" << std::endl;}
};

struct C : public B
{
    C()
    {
        f();
    }
    virtual void f() override {std::cout <<"C::f" << std::endl;}
};

int main()
try
{
    B b1() ;
    B b2{};
    std::cout << "q";
    
}
catch(const std::exception& e)
{
    std::cerr << e.what() << '\n';
}
