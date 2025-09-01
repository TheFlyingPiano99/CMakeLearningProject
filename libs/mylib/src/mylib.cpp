#include "mylib.h"
#include <print>
#include <iostream>

int myFunc(int a, int b) {
    a++;
    return a * b;
}

template<>
HelloClass<int>::HelloClass(int a0, int b0, int c0) : a{ a0 }, b{ b0 }, c{ c0 } {
    std::println("Constructor called.");
}


template<class T>
int HelloClass<T>::func() {
    return 42;
}

template<>
int HelloClass<int>::func() {
    return 42;
}

template<>
void HelloClass<int>::func(std::string_view str_view)
{
    std::cout << str_view << "\n";
}
