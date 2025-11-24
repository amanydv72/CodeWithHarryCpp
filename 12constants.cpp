// Demonstrates the use of const keyword to create constant variables
#include<iostream>
using namespace std;

int main(){
    const int a = 4;    // 'const' makes 'a' a read-only variable (constant)
    cout<<"The value of a was: "<<a<<endl;
    
    // a = 5;       // ERROR: This is not allowed! Constants cannot be modified
    
    cout<<"The value of a is: "<<a<<endl;
}

/*
Concepts Learned:
- The 'const' keyword makes a variable read-only (constant).
- Constants must be initialized when declared.
- Attempting to modify a const variable causes a compilation error.
- Constants help prevent accidental changes to important values.

Key Points To Remember:
- Use const for values that should never change (like PI, max size, etc.).
- Constants make code safer and easier to understand.
- const variables can improve performance (compiler optimizations).
- Convention: Some programmers use ALL_CAPS for constant names.
*/