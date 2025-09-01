#pragma once
#include <string_view>

int myFunc(int a, int b);

template<class T>
class HelloClass {
	T a, b, c;

public:
	HelloClass(T a0, T b0, T c0);

	int func();

	void func(std::string_view str_view);

};
