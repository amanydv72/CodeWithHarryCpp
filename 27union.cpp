// Demonstrates unions - similar to struct but shares memory among members
#include<iostream>
using namespace std;

union currency{
    int cash;
    char label;
    float dolla;
};

int main(){
    union currency c1;          // C-style declaration
    //  currency c1;            // Also valid in C++
    
    // Important: Only ONE member can be used at a time in a union
    // Assigning to a new member overwrites the previous one

    c1.cash = 4342;
    c1.label = 'A';     // c1.cash is overwritten (now garbage)
    c1.dolla = 60;      // c1.cash and c1.label are overwritten (now garbage)
    // cout<<c1.cash<<endl;         // Would print garbage value
    // cout<<c1.label<<endl;        // Would print garbage value
    cout<<c1.dolla<<endl;           // Prints 60 (current active member)

    c1.label = 'A';     // c1.cash and c1.dolla are overwritten
    cout<<c1.label<<endl;

    c1.cash = 4342;     // c1.label and c1.dolla are overwritten
    cout<<c1.cash<<endl;

    // Union is recommended for better memory management
    // It uses only the space of the largest member (saves memory)
    // All members share the same memory location

    return 0;
}

/*
Concepts Learned:
- Unions are like structures but all members share the same memory.
- Only one member can hold a valid value at any given time.
- Setting a new member overwrites all others.
- Union size = size of its largest member.

Key Points To Remember:
- Use union when you need only one member at a time (saves memory).
- struct gives each member its own memory; union shares one memory location.
- Accessing an inactive member gives garbage values.
- Unions are useful for memory-constrained systems or variant data types.
*/