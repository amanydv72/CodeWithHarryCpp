// Example: friend function accessing private members of two different classes
#include<iostream>
using namespace std;

class c2;       // Forward declaration - tells compiler c2 class will be defined later

class c1{
    int data1;
    public:
        void setValue(int value){
            data1 = value;
        }
        friend void sum(c1 x, c2 y);    // Declare friend function
};

class c2{
    int data2;
    public:
        void setValue(int value){
            data2 = value;
        }
        friend void sum(c1 x, c2 y);    // Same friend function declared in both classes
};

// Friend function can access private members of both c1 and c2
void sum(c1 x, c2 y){
    cout<<"Sum is "<<(x.data1+y.data2);     // Access private members from both classes
}

int main(){
    c1 a; c2 b;
    a.setValue(9);
    b.setValue(10);
    sum(a,b);       // Call friend function with objects from both classes
    return 0;
}

/*
Concepts Learned:
- A friend function can be a friend of multiple classes.
- Forward declaration is needed when function references a class not yet defined.
- Same function must be declared as friend in all classes whose private members it accesses.
- Friend functions bridge different classes that need to interact.

Key Points To Remember:
- Declare friend in each class that grants access.
- Forward declaration prevents "undefined class" errors.
- Friend functions aren't members of any class.
- Useful for operations involving objects of different classes.
*/