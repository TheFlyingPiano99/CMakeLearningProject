#pragma once
#include "mylib.h"
#include <print>

class MyClass {
public:
	void myFunc();

	MyClass() {
		std::println("Base constructor called.");
	}

protected:
	MyClass(int x) {
		std::println("Protected Base constructor called.");
	}

};

class MyChildClass : public MyClass {
	public:
	MyChildClass(int x) : MyClass(x) {
		std::println("Child constructor called.");
	}
};