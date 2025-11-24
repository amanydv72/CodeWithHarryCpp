// Pointer to derived class - base class pointer can point to derived class object
#include<iostream>
using namespace std;

class base{
    public:
        int var_base;
        void display(){
            cout<<"The value of var_base is "<<var_base<<endl;
        }
};

class derived: public base{
    public:
    int var_derived;
    void display(){
        cout<<"The value of var_base is "<<var_base<<endl;
        cout<<"The value of var_derived is "<<var_derived<<endl;
    }
};

int main(){
    base *base_class_pointer;
    base base_class_object;
    // base_class_pointer = &base_class_object;
    // base_class_pointer->var_base = 34;         // Valid
    // base_class_pointer->display();             // Valid - calls base::display()

    derived derived_class_object;
    
    // KEY CONCEPT: Base class pointer can point to derived class object
    base_class_pointer = &derived_class_object;     // Valid!
    base_class_pointer->var_base = 3;               // Valid: var_base exists in base
    // base_class_pointer->var_derived = 5;        // INVALID: base class pointer can only access base class members
    base_class_pointer->display();                  // Calls base::display() (not derived::display())
    // Even though pointer points to derived object, it calls base class function!
    
    // Derived class pointer pointing to derived object (normal case)
    derived *derived_class_pointer;
    // derived_class_pointer = &base_class_object;  // INVALID: Derived pointer CANNOT point to base object
    derived_class_pointer = &derived_class_object;  // Valid
    derived_class_pointer->var_base = 3400;         // Valid: inherited from base publicly
    derived_class_pointer->var_derived = 54;        // Valid: member of derived
    derived_class_pointer->display();               // Calls derived::display()

    return 0;
}

/*
Concepts Learned:
- Base class pointer can point to derived class object (polymorphism).
- Base pointer can only access base class members, not derived class members.
- Base pointer calls base class version of function, even when pointing to derived object.
- Derived class pointer CANNOT point to base class object.
- This is early binding (compile-time binding) - function resolved at compile time.
- For late binding (runtime polymorphism), use virtual functions.

Key Points To Remember:
- base *ptr = &derivedObj;        // Valid
- derived *ptr = &baseObj;        // Invalid
- Base pointer accessing derived object can only see base part.
- base_ptr->display() calls base::display() (not derived::display()).
- Use virtual functions to enable late binding (runtime polymorphism).
- This demonstrates the concept of upcasting (derived to base).
*/