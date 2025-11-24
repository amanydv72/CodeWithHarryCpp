// Demonstrates functions - reusable blocks of code that perform specific tasks
#include<iostream>
using namespace std;

// Function prototype (declaration) - tells compiler about the function
int sum(int a, int b);      // Full prototype with parameter names
// int sum(int, int);       // Also acceptable (parameter names optional in prototype)

int main(){
    int num1, num2;
    cout<<"Enter the value of num1: ";
    cin>>num1;
    cout<<"Enter the value of num2: ";
    cin>>num2;
    
    // Function call - executes the function and uses its return value
    cout<<"The value of their sum is: "<<sum(num1, num2);
    return 0;
}

// Function definition - the actual implementation
int sum(int a, int b){
    int c = a + b;
    return c;       // Returns the result to where function was called
}

/*
Concepts Learned:
- Functions are reusable code blocks that perform specific tasks.
- Function prototype declares the function before main().
- Function call executes the function with arguments.
- Function definition contains the actual code implementation.

Key Points To Remember:
- Functions help avoid code repetition and organize programs.
- Prototype syntax: returnType functionName(parameters);
- return statement sends a value back to the caller.
- Parameter names in prototype are optional (but helpful for documentation).
*/