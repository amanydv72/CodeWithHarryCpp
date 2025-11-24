// Inheritance - creating new class from existing class
#include<iostream>
using namespace std;

class Employee{
    public:
        int id;
        int salaray = 34;
        Employee(){}                // Default constructor
        Employee(int inputID){
            id = inputID;
        }
        void dispID(){
            cout<<"The employee ID is "<<id<<endl;
        }
};

/*
Inheritance Visibility Modes:
1. Default visibility mode is private.
2. Public visibility mode: public members of base class become public members of derived class.
3. Private visibility mode: public members of base class become private members of derived class.
4. Private members of base class are NEVER inherited.
*/

// Programmer is derived class, Employee is base class
class Programmer : Employee{        
    // id and salary are inherited PRIVATELY from base class Employee
    // Because no visibility mode specified, default is private
    public:
        Programmer(int inputID){    // Constructors are NOT inherited (neither are destructors)
            id = inputID;           // id inherited from base class Employee privately
        }
        void dispID(){
        // Base class dispID() was inherited but privately (not accessible outside)
        // So we create a public function to display id
            cout<<"The employee ID is "<<id<<endl;
        }
};

int main(){
    Employee a1(22), a2(23);
    a1.dispID();        // Call base class function
    a2.dispID();
    
    Programmer a3(24);
    a3.dispID();        // Call derived class function
    // a3.salaray would give error because salaray is privately inherited
    return 0;
}

/*
Concepts Learned:
- Inheritance: Derived class inherits properties and functions from base class.
- Visibility mode determines access level of inherited members.
- Default inheritance mode is private (if not specified).
- Private inheritance: public members of base become private in derived.
- Public inheritance: public members remain public in derived.
- Private members of base are never accessible in derived class.
- Constructors and destructors are NOT inherited.

Key Points To Remember:
- Syntax: class Derived : visibility-mode Base { };
- Private inheritance: inherited members not accessible outside derived class.
- Need to provide public interface in derived class for private inherited members.
- Always specify public/private/protected explicitly for clarity.
- Most common: public inheritance (maintains member accessibility).
*/