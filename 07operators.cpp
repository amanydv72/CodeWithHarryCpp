// Demonstrates different types of operators in C++
#include<iostream>
using namespace std;

int main(){
    int a=4, b=5;
    
    // Arithmetic Operators - used for mathematical calculations
    cout<<"The value of a and b is: "<<a<<" and "<<b<<endl;
    cout<<"Following are the arithmetic operators in C++"<<endl;
    cout<<"The value of a+b is: "<<a+b<<endl;   // Addition; endl for linebreak
    cout<<"The value of a-b is: "<<a-b<<endl;   // Subtraction
    cout<<"The value of a*b is: "<<a*b<<endl;   // Multiplication
    cout<<"The value of a/b is: "<<a/b<<endl;   // Division (integer division)
    cout<<"The value of a%b is: "<<a%b<<endl;   // Modulus (remainder)
    cout<<"The value of a++ is: "<<a++<<endl;   // Post-increment (use then increase)
    cout<<"The value of b-- is: "<<b--<<endl;   // Post-decrement (use then decrease)
    cout<<"The value of ++a is: "<<++a<<endl;   // Pre-increment (increase then use)
    cout<<"The value of --b is: "<<--b<<endl;   // Pre-decrement (decrease then use)
    cout<<endl;

    // Assignment Operators
    // int c=8, d=10;
    // char e='f';

    // Comparison Operators - return true (1) or false (0)
    cout<<"The value of a and b is: "<<a<<" and "<<b<<endl;
    cout<<"Following are the comparison operators in C++"<<endl;
    cout<<"The value of a==b is: "<<(a==b)<<endl;    // Equal to
    cout<<"The value of a!=b is: "<<(a!=b)<<endl;    // Not equal to
    cout<<"The value of a>b is: "<<(a>b)<<endl;      // Greater than
    cout<<"The value of a<b is: "<<(a<b)<<endl;      // Less than
    cout<<"The value of a>=b is: "<<(a>=b)<<endl;    // Greater than or equal to
    cout<<"The value of a<=b is: "<<(a<=b)<<endl;    // Less than or equal to
    cout<<endl;

    // Logical Operators - used to combine conditions
    cout<<"The value of a and b is: "<<a<<" and "<<b<<endl;
    cout<<"Following are the logical operators in C++"<<endl;
    cout<<"The value of (a && b) is: "<<(a && b)<<endl; // AND: true if both are true
    cout<<"The value of (a || b) is: "<<(a || b)<<endl; // OR: true if at least one is true
    cout<<"The value of !(a==b) is: "<<!(a==b)<<endl;   // NOT: reverses the result
    cout<<endl;
}

/*
Concepts Learned:
- Arithmetic operators: +, -, *, /, % for math operations.
- Comparison operators: ==, !=, >, <, >=, <= for comparing values.
- Logical operators: && (AND), || (OR), ! (NOT) for combining conditions.
- Post-increment (a++): use value first, then increase.
- Pre-increment (++a): increase first, then use value.

Key Points To Remember:
- Comparison operators return 1 for true and 0 for false.
- && requires both conditions to be true.
- || requires at least one condition to be true.
- % (modulus) only works with integers, gives remainder after division.
- Any non-zero value is treated as true in logical operations.
*/