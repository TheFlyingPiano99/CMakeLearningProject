#include <iostream>
#include <print>
#include "mylib.h"
#include "MyClass.h"
#include <concepts>
#include <functional>

constexpr int myConstExprFunc(int a) {
    return a * 2;
}

class MyConstClass {
    std::string name;
    int b;
public:
    constexpr MyConstClass() : name{ "Default name" }, b{0} {
    }
    
    MyConstClass(const MyConstClass& obj) : name{ obj.name }, b{obj.b} {
        std::println("Copy constr.");
    }

    MyConstClass(MyConstClass&& obj) : name{ std::move(obj.name) }, b{ obj.b } {
        std::println("Move constr.");
    }

    constexpr int myConstMethod(int a) const {
        return a + 10;
	}

    constexpr operator const char*() const{
        return name.c_str();
	}

    constexpr operator int() const {
        return 42;
	}

    constexpr void setB(const MyConstClass& obj) {
		b = obj.b;
    }

    constexpr std::string& getName() {
        return name;
	}

    MyConstClass operator=(const MyConstClass& obj) {
        std::println("Copy assignment.");
        if (this != &obj) {
            name = obj.name;
            b = obj.b;
        }
        return *this;
	}

    MyConstClass operator=(MyConstClass&& obj) {
        std::println("Move assignment.");
        if (this != &obj) {
            name = std::move(obj.name);
            b = obj.b;
        }
        return *this;
    }
};

template<typename T>
concept my_specific_concept = requires {
    new T();
    typename T::Cica;
    { T().hihi_haha(10) } -> std::integral;
}&& requires { {T().hihi_haha(5)} -> std::integral; };

template<my_specific_concept T>
void my_func(T val) {
	val.hihi_haha(10);
    std::println("my_func called.");
}

MyConstClass myObjReturnFunc() {
    int b = 5;
    int a = 10 + b;
    return MyConstClass();
}

class Hihi {
    public:
    int hihi_haha(int a) {
        return a * 2;
	}

    class Cica {
    };
};

template<typename T> requires std::integral<T>
T hello_func(T val) {
    constexpr bool boolRes = std::is_same<T, int>::value;
    if (boolRes) {
        std::println("It's int.");
    }
    else {
        std::println("It's not int.");
	}
    return 42;
}

union MyUnion {
    int a;
    float b;
    char c;
};

/*
* Recursive variadic template function to add numbers.
*/
template<std::integral T, typename... Args> requires (std::is_same<T, Args>::value && ...)
constexpr T adder(T first_arg, Args... args)
{
    if constexpr (sizeof...(args) == 0) {
        return first_arg;
    }
    else {
        return first_arg + adder(args...);
    }
}

class ChildClass : public MyConstClass {
public:
    void childFunc() {
        std::println("Child func called.");
	}
};

struct GenericPtr {
    void* ptr;
    size_t type_hash;
};

int main(int argc, char* argv[]) {
    int a = 10;
    int b = 15;
    auto res = myFunc(a, b);
    int c = myFunc(a, b);
    std::cout << "Hello World!" << std::endl;
    std::println("The result is {}", res);
    //std::println("The result is unknown.");
    HelloClass<int> helloObj{ 0, 1, 2 };
    std::println("Val = {}", helloObj.func());
    std::string str0{ "Test string." };

    helloObj.func(str0);

    MyClass myObj;
    myObj.myFunc();

    constexpr int constExprVal = 21;
    constexpr auto retVal = myConstExprFunc(constExprVal);
    constexpr auto obj = MyConstClass();
    constexpr std::string str = (const char*)obj;
    std::println("Formated str = {}", str);

    // Assignments and copy/move constructors:
    MyConstClass obj2{ obj };
    std::cout << "Obj2 name: " << obj2.getName() << std::endl;
    MyConstClass obj3{ std::move(obj2) };
    std::cout << "Obj2 name: " << obj2.getName() << "Obj3 name: " << obj3.getName() << std::endl;
    obj2 = myObjReturnFunc();
    std::cout << "Obj2 name: " << obj2.getName() << std::endl;

    // Concepts:
    my_func(Hihi());
    hello_func((char)10);
    hello_func((short)10);
    hello_func((int)10);
    hello_func((long long)10);

    // Unions:
    MyUnion u;
    u.a = 10;
    std::cout << "Union a: " << u.a << std::endl;
    u.b = 10.5f;
    std::cout << "Union a: " << u.a << std::endl;
    std::cout << "Union b: " << u.b << std::endl;

    // Variadic template function:
    constexpr auto sum = adder(1, 2, 3, 4, 5);
    std::println("Sum = {}", sum);

    // Lambdas:
    auto my_lambda = [](auto var0, auto var1) { return var0 * var1 - var0; };
    auto lambda2 = [](auto l0, auto var) { return l0(var, var * 2) + var * 2; };
    auto lambda_res = my_lambda(10, 20);
    std::println("Lambda res = {}", lambda_res);
    std::println("Lambda2 res = {}", lambda2(my_lambda, 11));

    auto functional = [](auto lambda, auto var) {return [lambda, var]() { return lambda(var, 10); }; };
    functional(my_lambda, 11)();
    std::function<int(int, int)> func = [](auto var, auto var1) { return var * 10 + std::pow(var1, 3); };
    int f_res = func(12, 5);
    std::println("", functional(func, 13)());
    constexpr auto lazy_adder = []<std::integral T>(auto adderFunc, T arg) { return [adderFunc, arg]() { std::println("Adder func called."); return adderFunc() + arg; }; };
    constexpr auto const_func = []<std::integral T>(T arg) { return [arg]() { std::println("Const func called."); return arg; }; };
    constexpr auto ladder = lazy_adder(lazy_adder(lazy_adder(lazy_adder(const_func(1), 2), 3), 4), 5);
    std::println("Created lazy adder.");    // Actually it was created in compile time.
    std::println("Lazy adder sum = {}", ladder());

    std::predicate<double> auto pred = [](double val) { return val > 10; };
    std::println("Predicate res = {}", pred(15.0));

    // Typeid:
    ChildClass obj4;
    ChildClass obj5;
    MyConstClass obj6;
    std::println("TypeID: {}", typeid(obj4).name());

    if constexpr (typeid(obj4) == typeid(obj5)) {
        std::println("Same type.");
    }
    else {
        std::println("Different types.");
    }

    if constexpr (typeid(obj4) == typeid(obj6)) {
        std::println("Same type.");
    }
    else {
        std::println("Different types.");
    }

    // Casting:
    int intVal = 64;
    int& otherIntVal = intVal;
    otherIntVal = 128;
    std::println("Int val = {}", intVal);
    const int& otherIntVal2 = intVal;
    const_cast<int&>(otherIntVal2) = 4;
    std::println("Int val = {}", intVal);

    auto divious_func = [](const int& val) { const_cast<int&>(val) = 68; }; // Trust me bro...
    divious_func(intVal);
    std::println("Int val = {}", intVal);
    float fval = static_cast<float>(intVal);
    std::println("Float val = {}", fval);
    auto ptr = static_cast<MyConstClass*>(&obj4);
    std::println("Ptr name = {}", ptr->getName());
    obj4.childFunc();

    std::vector<void*> pointers{ nullptr, nullptr, nullptr, nullptr, nullptr };
    pointers[0] = &obj4;
    pointers[1] = &obj5;
    std::println("Ptr0 name = {}", static_cast<MyConstClass*>(pointers[0])->getName());
    
	void* vptr = &obj4;
    std::println("Typeid = {}", typeid(vptr).name());

	std::vector<GenericPtr> gen_ptrs{ {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0} };

    gen_ptrs[0] = { &obj4, typeid(&obj4).hash_code() };

    try
    {
        throw std::runtime_error("Test exception.");
    }
    catch (const std::runtime_error&)
    {
    }

    MyChildClass childObj(5);

    return 0;
}