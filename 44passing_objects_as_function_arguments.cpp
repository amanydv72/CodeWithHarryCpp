// Demonstrates passing objects as function arguments
#include<iostream>
using namespace std;

class complex{
    int a, b;       // Real and imaginary parts
    
    public:
        void setData(int a1, int b1){
            a = a1;
            b = b1;
        }
        
        // Function that takes two complex objects as parameters
        void setDataBySum(complex o1, complex o2){
            // Can access private members of o1 and o2 because we're inside the class
            a = o1.a + o2.a;    // Add real parts
            b = o1.b + o2.b;    // Add imaginary parts
        }
        
        void printComplex(){
            cout<<"The complex number is "<<a<<" + "<<b<<"i"<<endl;
        }
};

int main(){
    complex o1, o2, o3;

    o1.setData(2,3);        // o1 = 2 + 3i
    o1.printComplex();

    o2.setData(5,6);        // o2 = 5 + 6i
    o2.printComplex();

    o3.setDataBySum(o1,o2); // o3 = o1 + o2 = 7 + 9i
    o3.printComplex();
    return 0;
}

/*
Concepts Learned:
- Objects can be passed as function arguments just like basic data types.
- Member functions can access private data of objects passed as parameters.
- Useful for operations involving multiple objects (like addition here).
- Objects are passed by value by default (copy is created).

Key Points To Remember:
- Functions can take objects of the same class as parameters.
- Member functions of a class can access private members of all objects of that class.
- By default, objects are passed by value (copy is made).
- For large objects, consider passing by reference to avoid copying overhead.
*/