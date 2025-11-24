// Demonstrates the scope resolution operator (::)
#include<iostream>
using namespace std;

int c = 44;     // Global variable c

int main(){
    int a, b;
    cout<<"Enter the value of int a: ";
    cin>>a;
    cout<<"Enter the value of int b: ";
    cin>>b;
    
    int c = a + b;  // Local variable c (shadows the global c)
    cout<<"The value of int c is: "<<c<<endl;   // Prints local c
    
    // :: (scope resolution operator) is used to access the global variable
    cout<<"The value of global int c is: "<<::c;    
    // Above line will throw an error if global variable c is not declared
    return 0;
}

/*
Concepts Learned:
- The :: (scope resolution operator) accesses global variables when a local variable has the same name.
- Without ::, the local variable is used by default.
- :: helps distinguish between local and global variables with identical names.

Key Points To Remember:
- ::variableName accesses the global version of that variable.
- Local variables hide (shadow) global variables with the same name.
- The scope resolution operator is also used with classes and namespaces.
- Use meaningful variable names to avoid needing :: often.
*/