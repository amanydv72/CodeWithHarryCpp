// Introduction to classes - blueprint for creating objects with data and functions
#include<iostream>
using namespace std;

class Employee{
    // private: data is hidden from outside (default access modifier for class)
    private: int a, b, c;
    
    // public: accessible from anywhere
    public: int d, e;
    
    // Function prototypes - these are accessible because they're public
    void setData(int a, int b, int c);
    void getData(){
        cout<<"The value of a is: "<<a<<endl;
        cout<<"The value of b is: "<<b<<endl;
        cout<<"The value of c is: "<<c<<endl;
        cout<<"The value of d is: "<<d<<endl;
        cout<<"The value of e is: "<<e<<endl;
    }
};

// Function definition outside class using scope resolution operator ::
void Employee :: setData(int a1, int b1, int c1){
    a = a1;         // a, b, c refer to class member variables
    b = b1;
    c = c1;
}

int main(){
    Employee Harry;     // Create an object of Employee class
    // Harry.a=34;      // ERROR: Won't work because 'a' is private (inaccessible)
    Harry.setData(1,2,3);   // Use public function to set private variables
    Harry.d=4;              // Can access public variables directly
    Harry.e=5;
    Harry.getData();        // Call function to display all data
    return 0;
}

/*
Concepts Learned:
- Class is a user-defined data type that bundles data and functions together.
- Objects are instances of a class (like variables are instances of a data type).
- private members can only be accessed within the class.
- public members can be accessed from anywhere.
- :: (scope resolution operator) defines functions outside the class.

Key Points To Remember:
- Class members are private by default (unlike struct which is public).
- Encapsulation: hiding data and providing public functions to access it.
- Objects are created like variables: ClassName objectName;
- Use dot operator (.) to access public members of an object.
*/