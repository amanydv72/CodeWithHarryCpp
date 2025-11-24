#include<iostream>
using namespace std;

// Regular function (not template)
void f1(int a){
    cout<<"AE AE AE AE "<<a<<endl;
}

// Template function (generic version)
template <class T>
void f1(T a){
    cout<<"muda da yo "<<a<<endl;
}

int main(){
    f1(3);          // Which f1 will be called?
    // ANSWER: Regular function f1(int a) will be called
    // RULE: When both regular function and template function match:
    // Exact match (regular function) takes HIGHEST PRIORITY
    // Template function is used only when no exact match exists
    // Output will be: AE AE AE AE 3
    
    // If we call: f1(3.5), template version will be used (no exact match for double)
    // If we call: f1('c'), template version will be used (no exact match for char)
    return 0;
}

/*
Concepts Learned:
1. Template functions and regular functions can have same name (overloading)
2. Compiler prioritizes exact match over template version
3. Regular function wins if parameter type exactly matches
4. Template function is backup when no exact match exists
5. This is called function overloading resolution
6. Compiler chooses most specific version available

Key Points To Remember:
1. Exact match has highest priority in function overloading
2. Template functions are more generic, regular functions are more specific
3. Specific version always preferred over generic version
4. Useful for optimizing specific cases while having generic fallback
5. Can have both template and non-template versions of same function
6. Overload resolution happens at compile time
*/