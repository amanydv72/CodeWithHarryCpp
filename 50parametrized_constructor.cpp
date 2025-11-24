// Demonstrates parametrized constructor - constructor that accepts arguments
#include<iostream>
using namespace std;

class complex{
    int real, img;
    public:
        void setData(int value1, int value2){
            real = value1;
            img = value2;
        }
        void dispData(){
            cout<<"The complex num is: "<<real<<" + "<<img<<"i"<<endl;
        }
        complex(int a, int b);      // Parametrized constructor declaration
};

complex :: complex(int a, int b){
    // Parametrized constructor - takes parameters to initialize object
    real = a;
    img = b;
}

int main(){
    // complex c1, c2, c3;      // ERROR: No default constructor available now
    // Once you define a parametrized constructor, default constructor is no longer provided

    // Method 1: Implicit call (looks like function call)
    complex c1(3,4);
    c1.dispData();

    complex c2(0,0);
    c2.setData(4,5);            // setData overwrites values set by constructor
    c2.dispData();

    // Method 2: Explicit call (explicitly calls constructor)
    complex c3 = complex(5,6);
    c3.dispData();
    return 0;
}

/*
Concepts Learned:
- Parametrized constructor accepts arguments to initialize objects with specific values.
- Two ways to call: implicit c1(3,4) or explicit c1 = complex(3,4).
- When you define a parametrized constructor, compiler doesn't provide default constructor.
- More convenient than creating object then calling setter function.

Key Points To Remember:
- Useful when you always need specific values at object creation.
- Implicit syntax: ClassName obj(args);
- Explicit syntax: ClassName obj = ClassName(args);
- If you need both default and parametrized, define both constructors.
*/