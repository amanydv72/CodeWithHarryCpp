// Introduction to constructors - special functions that initialize objects automatically
#include<iostream>
using namespace std;

class complex{
    int real, img;
    public:
        void setData(int value1, int value2){
            real = value1;
            img = value2;
        }
        void dispData(){
            cout<<"The complex num is: "<<real<<" + "<<img<<"i"<<endl;
        }
        complex(void);      // Constructor declaration (must be in public section)
};

// Constructor definition - has same name as class, no return type
complex :: complex(void){       
    // Default constructor - takes no parameters
    real = 0;       // Initialize members to default values
    img = 0;
    // cout<<"Hello World"<<endl;   // Executes automatically when object is created
}

int main(){
    complex c1, c2, c3;     // Constructors automatically invoked when objects are created
    c1.dispData();          // Shows default values (0 + 0i)
    c2.setData(3,4);        // Override default values
    c2.dispData();
    c3.dispData();          // Shows default values
    return 0;
}

/*
Concepts Learned:
- Constructor is a special function that runs automatically when object is created.
- Has same name as the class.
- No return type (not even void).
- Default constructor takes no parameters.
- Used to initialize object data members.

Key Points To Remember:
- Constructors must be in public section.
- Called automatically - you don't call them explicitly.
- Default constructor: no parameters.
- If you don't write a constructor, C++ provides a default one.
*/