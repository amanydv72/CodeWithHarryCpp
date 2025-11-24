// Demonstrates the difference between local and global variables
#include<iostream>
using namespace std;

int glo = 89;       // Global variable - can be accessed from anywhere in the file

void print(){
    cout<<glo;
    // This prints the global value of glo because there's no local variable named glo here
}

int main(){
    int glo = 7;    // Local variable - only exists inside main function
    cout<<glo<<"\n";    // Prints the local value of glo (7)
    
    print();    // Calls print function which prints the global value (89)
    // Local variable takes precedence over global variable when both have same name
    return 0;
}

/*
Concepts Learned:
- Global variables are declared outside all functions and can be used anywhere.
- Local variables are declared inside a function and only exist within that function.
- If local and global variables have the same name, the local one is used first.
- Different functions can access the same global variable.

Key Points To Remember:
- Local variables "shadow" (hide) global variables with the same name.
- Global variables exist for the entire program lifetime.
- Local variables are created when the function starts and destroyed when it ends.
- Use local variables when possible to avoid accidental changes to data.
*/