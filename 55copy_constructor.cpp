// Copy constructor - creates new object as copy of existing object
#include<iostream>
using namespace std;

class number{
    int a;
    public:
        number(){         // Default constructor
            a = 0;
        }
        number(int x){      // Parametrized constructor
            a = x;          // Sets value of a to the parameter x
        }
        // Copy constructor: same name as class, takes object reference as parameter
        // If no copy constructor is found, compiler provides a default copy constructor
        number(number &object){ 
            a = object.a;   // Copy value from passed object to current object
            cout<<"Copy constructor called!!!\n";
        }
        void display(){
            cout<<"The value is "<<a<<endl;
        }
};

int main(){
    number x, y, z(45);     // x and y use default constructor, z uses parametrized constructor
    x.display();            // Shows 0
    y.display();            // Shows 0
    z.display();            // Shows 45

    // CASE 1: Copy constructor called during object declaration
    number z1(z);       // Copy constructor called - z1 created as copy of z
    // z1.a = z.a (45)
    z1.display();       // Shows 45

    // NOTE: Even without user-defined copy constructor, this would work
    // C++ provides default copy constructor if you don't define one
    // Default copy constructor does memberwise copy

    // CASE 2: Simple assignment - NO copy constructor called
    number z2;
    z2 = z;         // Assignment operator (=) used, NOT copy constructor
    // This copies value but doesn't invoke copy constructor
    // Copy constructor only called during initialization, not during assignment
    z2.display();       // Shows 45

    // CASE 3: Initialization syntax - Copy constructor called
    number z3 = z;  // Copy constructor called
    // Looks like assignment but it's actually initialization
    // number z3 = z; is equivalent to number z3(z);
    // Copy constructor invoked because we initialize z3 with z during declaration
    z3.display();       // Shows 45

    // number z4 = number(z);      // throws compiler error for some reason
    // z4.display();
    return 0;
}

/*
Concepts Learned:
- Copy constructor creates new object as exact copy of existing object.
- Syntax: ClassName(ClassName &obj) - takes reference to avoid infinite recursion.
- Called when: (1) ClassName obj1(obj2); (2) ClassName obj1 = obj2;
- NOT called for: obj1 = obj2; (this is assignment after creation).
- Compiler provides default copy constructor if you don't define one.
- Default copy constructor does shallow copy (memberwise copy).

Key Points To Remember:
- Must pass by reference (&) to avoid infinite loop.
- Three ways object can be copied: (1) Declaration with object (2) Pass to function (3) Return from function.
- Copy during initialization ≠ Assignment after creation.
- number z3 = z; looks like assignment but is actually initialization (calls copy constructor).
- Custom copy constructor needed for deep copy when class has pointers/dynamic memory.
*/