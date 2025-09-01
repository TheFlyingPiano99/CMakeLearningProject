#include <iostream>
#include <print>
#include "mylib.h"
#include "MyClass.h"

#pragma comment(lib, "mylib.lib")

int main (int argc, char *argv[]) {
    int a = 10;
    int b = 15;
    auto res = myFunc(a, b);
    int c = myFunc(a, b);
    std::cout << "Hello World!" << std::endl;
    std::println("The result is {}", res);
    //std::println("The result is unknown.");
    HelloClass<int> helloObj{ 0, 1, 2 };
    std::println("Val = {}", helloObj.func());
    std::string str0{"Test string."};
    
    helloObj.func(str0);

    MyClass myObj;
    myObj.myFunc();

    return 0;
}
