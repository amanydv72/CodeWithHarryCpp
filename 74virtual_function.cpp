// Virtual function - enables runtime polymorphism (late binding)
#include<iostream>
using namespace std;

class base{
    public:
        int var_base = 1;
        
        virtual void display(){     // Virtual function - marked with 'virtual' keyword
            cout<<"The value of var_base is "<<var_base<<endl;
        }
};

class derived: public base{
    public:
    int var_derived = 2;
    
    void display(){     // Overrides base class virtual function
        cout<<"The value of var_base is "<<var_base<<endl;
        cout<<"The value of var_derived is "<<var_derived<<endl;
    }
};

int main(){
    base *base_class_pointer;
    derived derived_class_object;
    base_class_pointer = &derived_class_object;
    
    // KEY CONCEPT: Because display() is virtual in base class,
    // the derived class version will be called (runtime polymorphism)
    base_class_pointer->display();      // Calls derived::display() (not base::display())!
    // Without 'virtual', would call base::display()
    // With 'virtual', calls derived::display() (dynamic binding)
    
    return 0;
}

/*
Concepts Learned:
- Virtual function: Function in base class marked with 'virtual' keyword.
- Enables runtime polymorphism (late binding/dynamic binding).
- When base pointer points to derived object and calls virtual function:
  - Derived class version is executed (not base class version).
- Resolved at runtime based on actual object type (not pointer type).
- Without virtual: Compile-time binding (early binding) - base version called.
- With virtual: Runtime binding (late binding) - derived version called.

Key Points To Remember:
- Syntax: virtual return_type functionName() { }
- Only declare virtual in base class, not necessary in derived.
- Enables polymorphic behavior: same function call, different behavior.
- Use when you want derived class to override base class behavior.
- Resolved at runtime using vtable (virtual table) mechanism.
- Essential for polymorphism in object-oriented programming.
- Base pointer can now invoke derived functionality dynamically.
*/