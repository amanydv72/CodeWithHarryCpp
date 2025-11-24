#include<iostream>
using namespace std;

// Example: Demonstrates use of a "friend" function in C++.
// A friend function is a non-member function that is given access
// to the private and protected members of a class by declaring it
// with the `friend` keyword inside the class definition.

class complex{
    int a, b;
    public:
        void setData(int a1, int b1){
                        // initialize the real (a) and imaginary (b) parts
                        a=a1, b=b1;
        }
        void dispData(){
                        // print the complex number in a readable format
                        cout<<"The complex number is "<<a<<" + "<<b<<"i"<<endl;
        }
                // Declare a non-member function as a friend so it can access
                // private members `a` and `b` of this class.
                friend complex setDataBySum(complex o1, complex o2);
                // After this declaration, `setDataBySum` can read/write `a` and `b`.
};

complex setDataBySum(complex o1, complex o2){   // just another normal function
    complex o3;
        // Because setDataBySum is a friend of `complex`, it can access
        // the private members `a` and `b` of the parameters o1 and o2.
        o3.a = o1.a + o2.a;     // sum real parts
        o3.b = o1.b + o2.b;     // sum imaginary parts
    return o3;
}

int main(){
    complex o1, o2, o3;
    o1.setData(3,4);
    o1.dispData();

    o2.setData(5,6);
    o2.dispData();

    // o3.setDataBySum(o1,o2);      // invalid cause setDataBySum is not a member fn of class complex
        // Call the friend function like a normal function (not like a member fn)
        o3 = setDataBySum(o1,o2);       // it's just another normal function
    o3.dispData();
    return 0;
}

/*
Concepts Learned:
- Friend function: a non-member function declared with `friend` inside a class.
- It can access the class's private and protected members directly.
- Friendship is granted, not inherited — declaring a friend in one class
    does not make the friend function a member of the class or of other classes.

Key Points To Remember:
- A friend function is not a member function; it cannot be called
    using the dot operator (object.method()). Call it like a free function.
- Use `friend` sparingly — it breaks encapsulation if overused.
- Declaring a function `friend` only affects access control; it does
    not change linkage, calling convention, or object lifetime rules.
- A friend can be useful for implementing binary operators or
    helper functions that need access to object internals.
*/