// Demonstrates inline functions - optimization technique for small, frequently called functions
// inline fn not recommended for recursions, static variables,
// loops, switch, go-to, return type fn without return statements

#include<iostream>
using namespace std;

// inline keyword suggests to compiler to insert function code directly at call site
inline int sum(int a, int b){
    return a + b;
}
// Inline function helps execute the function code directly where it's called (no function call overhead)
// Recommended for small and simple functions
// Not recommended for heavy functions as it increases the program size
// Avoids the overhead of function call (pushing/popping stack, jumping to function address)

// Example showing why inline is not recommended with static variables
// On second call of a function, the value of a static variable remains from previous call
int prod(int a, int b){
    static int c = 0;   // This runs only once (first call)
    c = c + 1;      // Next time this fn is called, c value is retained
    return a*b+c;
}
inline int INLINEprod(int a, int b){
    static int c = 0;   // This runs only once
    c = c + 1;      // Next time this fn is called, c value is retained
    return a*b+c;
}

int main(){
    int a, b;
    cout<<"Enter the value of a and b:\n";
    cin>>a>>b;
    
    // Multiple calls to inline function - code is inserted at each location
    cout<<"The value of their sum is: "<<sum(a,b)<<endl;
    cout<<"The value of their sum is: "<<sum(a,b)<<endl;
    cout<<"The value of their sum is: "<<sum(a,b)<<endl;
    cout<<"The value of their sum is: "<<sum(a,b)<<endl;
    cout<<"The value of their sum is: "<<sum(a,b)<<endl<<endl;

    // Regular function with static variable - increments each call
    cout<<"The value of their product+staticVARc is: "<<prod(a,b)<<endl;
    cout<<"The value of their product+staticVARc is: "<<prod(a,b)<<endl;
    cout<<"The value of their product+staticVARc is: "<<prod(a,b)<<endl;
    cout<<"The value of their product+staticVARc is: "<<prod(a,b)<<endl;
    cout<<"The value of their product+staticVARc is: "<<prod(a,b)<<endl<<endl;

    // Inline function with static variable - behavior is same as regular
    cout<<"Using inline:\nThe value of their product+staticVARc is: "<<INLINEprod(a,b)<<endl;
    cout<<"The value of their product+staticVARc is: "<<INLINEprod(a,b)<<endl;
    cout<<"The value of their product+staticVARc is: "<<INLINEprod(a,b)<<endl;
    cout<<"The value of their product+staticVARc is: "<<INLINEprod(a,b)<<endl;
    cout<<"The value of their product+staticVARc is: "<<INLINEprod(a,b)<<endl;
    cout<<"lol it made no difference"<<endl<<endl;

    return 0;
}

/*
Concepts Learned:
- inline keyword requests compiler to insert function code at call site instead of calling it.
- Reduces function call overhead for small, frequently used functions.
- Compiler may ignore inline request for complex functions.
- Not recommended for: recursion, static variables, loops, switch statements.

Key Points To Remember:
- inline is a suggestion to compiler, not a command (compiler decides).
- Good for small functions (1-3 lines) called frequently.
- Trade-off: faster execution but larger executable size.
- Modern compilers often auto-inline without the keyword.
*/


    return 0;
}