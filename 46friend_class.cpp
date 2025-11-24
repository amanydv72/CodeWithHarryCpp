// Demonstrates friend class - entire class can access private members of another class
#include<iostream>
using namespace std;

class complex;      // Forward declaration (tells compiler complex class exists)

class calculator{
    public:
        int sum(int a1, int b1){
            return a1+b1;
        }
        // These functions will access private members of complex class
        int sumRealComplex(complex o1, complex o2);
        int sumImgComplex(complex o1, complex o2);
};

class complex{
    int a, b;       // Private members
    public:
        void getData(int a1, int b1){
            a=a1, b=b1;
        }
        void printData(){
            cout<<"The complex number is "<<a<<" + "<<b<<"i"<<endl;
        }
        
        // Option 1: Declaring individual functions as friends
        // friend int calculator :: sumRealComplex(complex o1, complex o2);
        // friend int calculator :: sumImgComplex(complex o1, complex o2);
        
        // Option 2: Declaring entire class as friend (simpler when many functions need access)
        friend class calculator;
};

// Now calculator functions can access private members a and b of complex
int calculator :: sumRealComplex(complex o1, complex o2){
    return o1.a + o2.a;     // Can access private member 'a'
}
int calculator :: sumImgComplex(complex o1, complex o2){
    return o1.b + o2.b;     // Can access private member 'b'
}

int main(){
    complex o1, o2;
    o1.getData(2,3);
    o1.printData();
    o2.getData(6,8);
    o2.printData();
    
    calculator comp;
    int r, i;
    r = comp.sumRealComplex(o1,o2);     // Add real parts
    i = comp.sumImgComplex(o1,o2);      // Add imaginary parts
    cout<<"The sum complex number is: "<<r<<" + "<<i<<"i"<<endl;
    return 0;
}

/*
Concepts Learned:
- Friend class: all member functions of one class can access private members of another.
- Forward declaration is needed when classes reference each other.
- Alternative to making individual functions friends.
- Simplifies code when multiple functions need access.

Key Points To Remember:
- Declare with: friend class ClassName;
- Friendship is granted, not taken (complex grants access to calculator).
- Friendship is not mutual (calculator can't grant access back to complex automatically).
- Friendship is not inherited (derived classes don't become friends).
*/