// Demonstrates arrays of objects - multiple objects stored in an array
#include<iostream>
using namespace std;

class employee{
    int id, salary;
    
    public:
        void getid(){
            cout<<"Enter the id of the employee: ";
            cin>>id;
        }
        void dispid(){
            cout<<"The id of the employee is: "<<id<<endl;
        }
};

int main(){
    employee fb[4];     // Array of 4 employee objects
    
    // Loop through array, call methods on each object
    for(int i=0; i<4; i++){
        fb[i].getid();      // Get data for each employee
        fb[i].dispid();     // Display data for each employee
    }
    return 0;
}

/*
Concepts Learned:
- You can create arrays of objects just like arrays of basic data types.
- Each element in the array is a complete object with its own data.
- Use array indexing with dot operator: arrayName[index].memberFunction().
- Useful for managing multiple similar entities.

Key Points To Remember:
- Syntax: ClassName arrayName[size];
- Each array element is an independent object.
- Access members using: arrayName[index].memberName.
- Loops make it easy to work with multiple objects.
*/