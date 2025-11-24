// Practical example of function overloading - calculating volumes of different shapes
#include<iostream>
using namespace std;

// Volume of cube (1 parameter)
int volume(int a){
    return a*a*a;
}

// Volume of cylinder (2 parameters)
float volume(int r, int h){
    return 3.14*r*r*h;
}

// Volume of cuboid (3 parameters)
int volume(int l, int b, int h){
    return l*b*h;
}

int main(){
    // Compiler automatically calls the correct overloaded function based on argument count
    cout<<"The volume of cube with side 4 is: "<<volume(4)<<endl;
    cout<<"The volume of cylinder with radius 3 and height 8 is: "<<volume(3,8)<<endl;
    cout<<"The volume of cuboid with sides 4, 3 and 7 is: "<<volume(4,3,7)<<endl;
    return 0;
}

/*
Concepts Learned:
- Function overloading based on number of parameters.
- Same function name (volume) for related operations on different shapes.
- Compiler selects function based on how many arguments are passed.
- Makes code more readable and maintainable.

Key Points To Remember:
- Overloading distinguished by: parameter count, parameter types, or both.
- All these volume functions are related but work on different shapes.
- User doesn't need to remember different function names.
- This is compile-time polymorphism (also called static polymorphism).
*/