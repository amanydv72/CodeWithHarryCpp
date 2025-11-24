// Single inheritance - one class inherits from one base class
#include<iostream>
using namespace std;

class base{
    int data1;      // Private by default
    public:
        int data2;
        void setData();
        int getData1();
        int getData2();
};

void base :: setData(){
    data1 = 22;
    data2 = 24;
}
int base :: getData1(){
    return data1;       // Public function to access private member
}
int base :: getData2(){
    return data2;
}

// Derived class with public inheritance
class derived : public base{
    int data3;
    public:
        void process();
        void display();
};

void derived :: process(){
    // data2 is directly accessible (public member of base class)
    // data1 is NOT directly accessible (private member)
    // Must use getData1() to access data1
    data3 = data2 * getData1();
}

void derived :: display(){
    cout<<"Data1 is "<<getData1()<<endl;        // Access via public function
    cout<<"Data2 is "<<data2<<endl;             // Direct access
    cout<<"Data3 is "<<data3<<endl;

}

int main(){
    derived d;          // Create derived class object
    d.setData();        // Call inherited function from base class
    d.process();        // Call derived class function
    d.display();        // Display all data
    return 0;
}

/*
Concepts Learned:
- Single inheritance: One derived class inherits from one base class.
- Private members of base class are not directly accessible in derived class.
- Use public functions to access private members of base class.
- Public inheritance: public members of base remain public in derived.
- Derived class can access inherited public members directly.

Key Points To Remember:
- Private data1: Cannot access directly, need getData1() function.
- Public data2: Can access directly in derived class.
- Member function definitions can be outside class using scope resolution (::).
- Derived class object can call both inherited and own functions.
- This is the simplest form of inheritance (one-to-one relationship).
*/