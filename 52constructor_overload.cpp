// Constructor overloading - multiple constructors with different parameters
#include<iostream>
using namespace std;

class complex{
    int a, b;
    public:
        // Parametrized constructor (both real and imaginary parts)
        complex(int x, int y){
            a = x;
            b = y;
        }
        // Parametrized constructor (only real part) - imaginary defaults to 0
        complex(int x){
            a = x;
            b = 0;
        }
        // Default constructor - both parts default to 0
        complex(){
            a = 0;
            b = 0;
        }
        void printComplex(){
            cout<<"The complex number is "<<a<<" + "<<b<<"i"<<endl;
        }
};

int main(){
    complex c1(3,4);        // Calls two-parameter constructor
    c1.printComplex();

    complex c2(7);          // Calls one-parameter constructor
    c2.printComplex();

    complex c3;             // Calls default constructor
    c3.printComplex();
    return 0;
}

/*
Concepts Learned:
- Constructor overloading allows multiple ways to create objects.
- Different constructors have different parameter lists.
- Compiler automatically selects the right constructor based on arguments.
- Provides flexibility - same class, different initialization methods.

Key Points To Remember:
- All overloaded constructors have same name (class name).
- They differ by number of parameters or parameter types.
- Useful when objects can be initialized in multiple ways.
- Example: Complex(3,4), Complex(5), or Complex() all valid.
- Having default constructor allows creating objects without arguments.
*/