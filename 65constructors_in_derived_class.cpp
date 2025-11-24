// Constructors in derived class - calling base class constructors
#include<iostream>
using namespace std;
/*
Constructor Execution Order Rules:
    Case 1:
    class B: public A{
    // Order: First A() constructor, then B() constructor
    };

    Case 2:
    class A: public B, public C{
    // Order: B() then C() and finally A()
    // Left to right in inheritance list
    };

    Case 3:
    class A: public B, virtual public C{
    // Order: C() (virtual base first), then B(), then A()
    // Virtual base classes are initialized first
    };
*/

// First base class
class base1{
    int b1;
    public:
        base1(int i){       // Parametrized constructor for base1
            b1 = i;
            cout<<"Contructor for base1 called."<<endl;
        }
        void print_base1(){
            cout<<"The value of base1 int is "<<b1<<endl;
        }
};

// Second base class
class base2{
    int b2;
    public:
        base2(int i){       // Parametrized constructor for base2
            b2 = i;
            cout<<"Contructor for base2 called."<<endl;
        }
        void print_base2(){
            cout<<"The value of base2 int is "<<b2<<endl;
        }
};

// Derived class inheriting from both base1 and base2
class derived: public base1, public base2{
    int d1, d2;
    public:
        // Derived class constructor with initialization list
        derived(int a, int b, int c, int d): base1(a), base2(b){

        // Base class constructors can be invoked using initialization list
        // base1(a) and base2(b) are being called here
        // This passes 'a' to base1's constructor and 'b' to base2's constructor

        // Constructors are not members, so they are NOT inherited by derived classes
        // But base class constructors can be invoked from derived class constructor
        
            d1 = c;
            d2 = d;
            cout<<"Contructor for derived class called."<<endl;
        }
        void print_derived(){
            cout<<"The value of d1 is "<<d1<<endl;
            cout<<"The value of d2 is "<<d2<<endl;
        }
};

int main(){
    derived d(3, 4, 5, 6);      // Calls: base1(3), base2(4), then derived constructor
    d.print_base1();
    d.print_base2();
    d.print_derived();
    return 0;
}

/*
NOTE:
Derived class constructor by default calls base class DEFAULT constructor.

If you created a parametrized constructor in base class and didn't make a default one,
then there will be NO default constructor in the base class.

Compiler only provides a default constructor when we don't define any constructors ourselves.

So in that case, derived class constructor won't be able to call the default constructor of base class.
This will lead to compile-time error.

To avoid this error, we explicitly call the parametrized constructors of base classes
using the derived class constructor with initialization list.

As shown in line 47: derived(int a, int b, int c, int d): base1(a), base2(b)

This is the concept of CONSTRUCTORS IN DERIVED CLASS.
*/

/*
Concepts Learned:
- Derived class constructors can call base class constructors using initialization list.
- Syntax: Derived(params) : Base1(args), Base2(args) { body }
- Constructors are NOT inherited, but can be invoked.
- Execution order: Base class constructors first, then derived class constructor.
- Without explicit call, compiler tries to call default base constructor.
- If no default base constructor exists, must use initialization list.

Key Points To Remember:
- Constructors not inherited but can be called explicitly.
- Use initialization list to pass arguments to base class constructors.
- Execution order: left to right in inheritance list, then derived.
- Virtual base class constructors called first (if any).
- Syntax: DerivedConstructor(params) : Base1(args1), Base2(args2) { }
- Essential when base classes have only parametrized constructors.
*/