// Demonstrates reference variables in C++
#include<iostream>
using namespace std;

int main(){
    int x = 8;      // x is the original variable
    int &y = x;     // y is a reference variable that refers to x
    
    // Important: y is NOT a copy of x, and it does NOT store x's address
    // y is simply another name (alias) for the same memory location as x
    // Any change to y will change x, and vice versa
    
    cout<<x<<endl;  // Both will print the same value
    cout<<y<<endl;  // because y and x refer to the same memory location
}

/*
Concepts Learned:
- A reference variable is an alias (another name) for an existing variable.
- Declared using & symbol: int &refVar = originalVar.
- References must be initialized when declared.
- Changes to the reference affect the original variable and vice versa.

Key Points To Remember:
- A reference is NOT a copy - it's the same variable with a different name.
- A reference is NOT a pointer - it doesn't store an address.
- References cannot be changed to refer to a different variable later.
- References are useful for function parameters to avoid copying large objects.
*/