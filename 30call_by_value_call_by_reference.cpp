// Demonstrates call by value vs call by reference (pointers and reference variables)
#include<iostream>
using namespace std;

// Call by value - receives copies of arguments
void valueSwap(int a, int b){
    int temp = a;
    a = b;
    b = temp;
    // Changes are made to copies, not original variables
}

// Call by reference using pointers - receives addresses
void referenceSwap(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
    // Changes affect the original variables through pointers
}

// Call by reference using reference variables - cleaner syntax
void referenceVarSwap(int &a, int &b){      
    int temp = a;
    a = b;
    b = temp;
    // a and b are aliases to original variables
}

int main(){
    int a, b;
    cout<<"Enter the value of num1: ";
    cin>>a;
    cout<<"Enter the value of num2: ";
    cin>>b;
    cout<<"The value of a and b is: "<<a<<"   "<<b<<endl<<endl;
    
    valueSwap(a,b);     // Pass copies - originals unchanged
    cout<<"After call by value function call:\nSwapped value of a and b is: "<<a<<"   "<<b<<endl<<endl;
    
    referenceSwap(&a,&b);   // Pass addresses - originals changed
    cout<<"After call by reference function call:\nSwapped value of a and b is: "<<a<<"   "<<b<<endl<<endl;
    
    referenceVarSwap(a,b);  // Pass references - originals changed
    cout<<"After call by reference variable function call:\nSwapped value of a and b is: "<<a<<"   "<<b<<endl;

    return 0;
}

/*
Concepts Learned:
- Call by value passes copies - changes don't affect originals.
- Call by reference (pointers) passes addresses - changes affect originals.
- Call by reference (reference variables) uses cleaner syntax - changes affect originals.
- Three different ways to pass parameters to functions.

Key Points To Remember:
- Use call by value when you don't want to modify originals.
- Use call by reference when you need to modify originals or avoid copying large data.
- Pointer method: pass &variable, use *parameter inside function.
- Reference variable method: use & in parameter, normal syntax inside function.
*/