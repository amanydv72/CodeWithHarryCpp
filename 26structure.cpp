// Demonstrates structures - custom data types that group different types together
#include<iostream>
using namespace std;

// Define a structure to represent an employee
struct employee{
    int ID;           // Member variables of different types
    char faveChar;
    float salary;
};

int main(){
    struct employee rishu;       // C-style declaration
    // employee rishu;           // Also valid in C++ (struct keyword optional)
    
    // Access structure members using dot (.) operator
    rishu.ID = 2345;
    rishu.faveChar = 'C';
    rishu.salary = 50000;
    
    cout<<"The ID of employee Rishu is: "<<rishu.ID<<endl;
    cout<<"The favorite character of employee Rishu is: "<<rishu.faveChar<<endl;
    cout<<"The salary of employee Rishu is: "<<rishu.salary<<endl;
    return 0;
}

/*
Concepts Learned:
- Structures group different data types under one name.
- Each variable inside a structure is called a member.
- Access members using the dot (.) operator.
- Structures create custom data types for organizing related data.

Key Points To Remember:
- Unlike arrays, structures can hold different data types.
- In C++, \"struct\" keyword is optional when creating variables.
- Structures are useful for representing real-world entities (employee, student, etc.).
- All members get their own memory space (unlike unions).
*/