// Multiple inheritance - one class inherits from multiple base classes
#include<iostream>
using namespace std;

// First base class
class base1{
    int base1int;
    public:
        void set_base1int(int a){
            base1int = a;
        }
        int get_base1int(){
            return base1int;
        }
};

// Second base class
class base2{
    int base2int;
    public:
        void set_base2int(int a){
            base2int = a;
        }
        int get_base2int(){
            return base2int;
        }
};

// Derived class inheriting from BOTH base1 and base2
class derived : public base1, public base2{     // Multiple inheritance syntax
    public:
        void show(){
            // Can access members from both base1 and base2
            cout<<"The value base1 is "<<get_base1int()<<endl;
            cout<<"The value base2 is "<<get_base2int()<<endl;
            cout<<"The value of their sum is "<<get_base1int()+get_base2int()<<endl;
        }
};

int main(){
    derived d;
    // Object 'd' has access to members from both base classes
    d.set_base1int(24);     // From base1
    d.set_base2int(42);     // From base2
    d.show();               // From derived class
    return 0;
}

/*
Concepts Learned:
- Multiple inheritance: One class inherits from multiple base classes.
- Syntax: class Derived : public Base1, public Base2, public Base3 { };
- Derived class gets members from all base classes.
- Useful when object has properties from multiple sources.
- Different from multilevel (A→B→C vs A,B→C).

Key Points To Remember:
- Multiple: One class has multiple parents (A,B → C).
- Multilevel: Chain of inheritance (A → B → C).
- Derived class can access all public members from all base classes.
- Separate base classes with commas in inheritance list.
- Can lead to diamond problem (solved using virtual base class).
- Real example: Student + Athlete → Student-Athlete.
*/