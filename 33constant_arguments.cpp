// Demonstrates constant arguments - prevents function from modifying parameters
#include<iostream>
using namespace std;

// A function cannot change the value of constant arguments passed to it
// Example: if we make a strlen() function, we don't want it to modify the string

void swap(const int *a, const int *b){
    // This swap will NOT work correctly
    // Because we're trying to modify what const pointers point to
    // const int* means "pointer to a constant int" - can't change the value being pointed to
    const int *temp = a;
    a = b;          // This only changes where pointer a points, not the actual values
    b = temp;       // Same here - just changing pointer addresses, not values
    // The actual integers remain unchanged
}

int main(){
    int a = 33, b = 44;
    cout<<"Before swap, a and b are:\n"<<a<<endl<<b<<endl;
    swap(&a,&b);    // Pass addresses but values won't change
    cout<<"After swap, a and b are:\n"<<a<<endl<<b<<endl;
    // Values remain unchanged because of const
    return 0;
}

/*
Concepts Learned:
- const keyword in parameters prevents function from modifying the argument.
- const int* means pointer to constant int (can't modify the value).
- Useful for read-only parameters (like strings in strlen()).
- Protects data from accidental modification inside functions.

Key Points To Remember:
- const parameters ensure function won't change the original data.
- const int* a means you can't change *a (the value).
- int* const a means you can't change a (the pointer itself).
- Use const for safety when function should only read, not modify data.
*/