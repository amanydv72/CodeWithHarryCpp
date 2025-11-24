// Demonstrates type casting - converting one data type to another
#include<iostream>
using namespace std;

int main(){
    int a = 3;
    float b = 45.32;
    
    cout<<"The value of int a is: "<<a<<endl;
    // Two ways to cast int to float:
    cout<<"The value of float a is: "<<(float)a<<endl;     // C-style cast
    cout<<"The value of float a is: "<<float(a)<<endl<<endl; // Function-style cast
    // Both (float)a and float(a) are valid ways to typecast
    
    cout<<"The value of float b is: "<<b<<endl;
    // Casting float to int truncates (removes) the decimal part
    cout<<"The value of int b is: "<<(int)b<<endl;         // C-style cast
    cout<<"The value of int b is: "<<int(b)<<endl<<endl;   // Function-style cast
    // Both (int)b and int(b) are valid
    
    int c = int(b);     // Store casted value in a variable
    cout<<"The value of int c is: "<<c<<endl<<endl;

    cout<<"int a + float b = "<<a+b<<endl;          // Result is float (wider type)
    cout<<"int a + (int)b = "<<a+(int)b<<endl;      // Result is int (both operands int)
    cout<<"int a + int(b) = "<<a+int(b)<<endl;      // Result is int
}

/*
Concepts Learned:
- Type casting converts a variable from one data type to another.
- Two syntaxes: C-style (int)var or function-style int(var).
- Casting float to int removes the decimal part (truncates, not rounds).
- When mixing types in operations, C++ automatically promotes to the wider type.

Key Points To Remember:
- Casting float to int loses decimal precision permanently.
- int + float results in float (automatic promotion).
- Explicit casting gives you control over type conversions.
- Be careful: casting can cause data loss or overflow.
*/