// Demonstrates function overloading - same function name, different parameters
#include<iostream>
using namespace std;

// Multiple functions with same name but different parameter types
void print(int){
    cout<<"You passed an integer dattebane."<<endl;
}
void print(float){
    cout<<"You passed a floating point number dattebane."<<endl;
}
void print(double){
    cout<<"You passed a double number dattebane."<<endl;
}
void print(long double){
    cout<<"You passed a long double number dattebane."<<endl;
}

int main(){
    print(3);       // Calls print(int)
    print(3.3f);    // Calls print(float) - f suffix
    print(3.3);     // Calls print(double) - default for decimals
    print(3.3l);    // Calls print(long double) - l suffix
    return 0;
}

/*
Concepts Learned:
- Function overloading allows multiple functions with the same name.
- Functions must differ in number or type of parameters.
- Compiler chooses the right function based on arguments passed.
- Makes code more intuitive - same operation name for different types.

Key Points To Remember:
- Overloading is resolved at compile time (compile-time polymorphism).
- Return type alone cannot distinguish overloaded functions.
- Parameter types, count, or order must differ.
- Very useful for operations that work on different data types.
*/