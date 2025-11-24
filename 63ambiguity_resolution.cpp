// Ambiguity resolution in multiple inheritance when both base classes have same function name
#include<iostream>
using namespace std;

// First base class with greet() function
class base1{
    public:
        void greet(){
            cout<<"Hello"<<endl;
        }
};

// Second base class also with greet() function
class base2{
    public:
        void greet(){
            cout<<"Hii"<<endl;
        }
};

// Derived class inheriting from both base1 and base2
class derived : public base1, public base2{
    public:
        // Resolve ambiguity by specifying which base class greet() to use
        void greet(){
            base1 :: greet();       // Use scope resolution to specify base1's greet()
            // Could also use: base2 :: greet(); to use base2's version
        }
};

int main(){
    base1 b1;
    b1.greet();     // Calls base1::greet() - prints "Hello"
    
    base2 b2;
    b2.greet();     // Calls base2::greet() - prints "Hii"
    
    derived d;
    d.greet();      // Calls derived::greet() which calls base1::greet()
    // Without the override, d.greet() would be ambiguous (compiler error)
    return 0;
}

/*
Concepts Learned:
- Ambiguity occurs when multiple base classes have functions with same name.
- Compiler cannot decide which version to call.
- Resolve using scope resolution operator (::) to specify which base class.
- Derived class can override and choose which base class function to use.
- Without resolution, calling d.greet() would cause compile error.

Key Points To Remember:
- Ambiguity: Multiple inheritance with same function names in bases.
- Resolution: Use BaseClassName::functionName() inside derived class.
- Can call both: base1::greet() then base2::greet() if needed.
- Scope resolution (::) specifies which class's function to use.
- Always override ambiguous functions in derived class for clarity.
- Alternative: Call explicitly: d.base1::greet() or d.base2::greet() in main.
*/