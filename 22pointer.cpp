// Introduction to pointers - variables that store memory addresses
#include<iostream>
using namespace std;

int main(){
    int a = 4;
    // Pointer is a data type that stores the address of another variable
    int *b = &a;    // b is a pointer to int, storing address of a
    
    // & --> address-of operator (gets the address)
    // * --> dereference operator (gets the value at an address)
    
    cout<<a<<endl;      // Prints the value of a (4)
    cout<<&a<<endl;     // Prints the address of a (memory location)
    cout<<b<<endl;      // Prints the address of a (same as &a)
    cout<<*b<<endl;     // Prints the value at address b points to (4)
    return 0;
}

/*
Concepts Learned:
- A pointer is a variable that stores a memory address.
- Declaration: datatype *pointerName;
- & (address-of) operator gets the address of a variable.
- * (dereference) operator accesses the value at an address.

Key Points To Remember:
- Pointers must match the data type they point to (int*, float*, etc.).
- &variable gives you the address.
- *pointer gives you the value at that address.
- Pointers are powerful but must be used carefully to avoid errors.
*/