#include <iostream>

using namespace std;

class A{
public:
	A() { cout << "Konstruktor tridy A\n"; }
	~A() { cout << "Destruktor tridy A\n"; }
};

class B: virtual public A{
public:
	B() { cout << "Konstruktor tridy B\n"; }
	~B() { cout << "Destruktor tridy B\n"; }
};

class C: virtual public A{
public:
	C() { cout << "Konstruktor tridy C\n"; }
	~C() { cout << "Destruktor tridy C\n"; }
};

class E: public A{
public:
	E() { cout << "Konstruktor tridy E\n"; }
	~E() { cout << "Destruktor tridy E\n"; }
};

class D: public B, public C{
public:
	D() { cout << "Konstruktor tridy D\n"; }
	~D() { cout << "Destruktor tridy D\n"; }
};

class F: public D, public E{
public:
	F() { cout << "Konstruktor tridy F\n"; }
	~F() { cout << "Destruktor tridy F\n"; }
};

int main(){
	F instance;
    return 0;
}
