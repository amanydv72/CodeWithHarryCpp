// Demonstrates static variables in classes - shared across all objects
#include<iostream>
using namespace std;

class employee{
    int id;                 // Regular member variable (each object has its own)
    static int count;       // Static variable (shared by ALL objects of this class)
    
    public:
        void getid();
        void dispid();
};

// Static variables must be initialized outside the class
int employee :: count=0;
// int employee :: count;      // Also initializes count to zero

void employee :: getid(){
    // count is shared, so it keeps track of total employees created
    cout<<"For employee no. "<<count+1<<", enter the employee id : ";
    cin>>id;
    count++;        // Increment shared counter
}

void employee :: dispid(){
    cout<<"The id is: "<<id<<endl;
}

int main(){
    employee herry, rohen, lovesh;      // Three separate objects
    
    herry.getid();      // count becomes 1
    herry.dispid();

    rohen.getid();      // count becomes 2 (shared across objects)
    rohen.dispid();

    lovesh.getid();     // count becomes 3
    lovesh.dispid();
    return 0;
}

/*
Concepts Learned:
- Static variables are shared by all objects of a class.
- Only one copy exists regardless of how many objects are created.
- Must be initialized outside the class definition.
- Useful for tracking information common to all objects.

Key Points To Remember:
- Static variables maintain their value across all objects.
- Declared with 'static' keyword inside class.
- Initialized outside using ClassName::variableName = value.
- Common uses: counting objects, sharing configuration, singleton pattern.
*/