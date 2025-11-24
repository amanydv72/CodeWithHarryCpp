// Demonstrates pointer to pointer (double pointer)
#include<iostream>
using namespace std;

int main(){
    int a=4, *b=&a, **c=&b;     // **c is a double pointer: it points to a pointer
    
    cout<<a<<endl;      // Prints the value of a (4)
    cout<<&a<<endl;     // Prints the address of a
    cout<<b<<endl;      // Prints the address of a (b stores address of a)
    cout<<*b<<endl;     // Prints the value of a (dereference b)

    cout<<&b<<endl;     // Prints the address of pointer b itself
    cout<<c<<endl;      // Prints the address of pointer b (c stores address of b)
    cout<<*c<<endl;     // Prints the address of a (dereference c once)
    cout<<**c<<endl;    // Prints the value of a (dereference c twice)
    return 0;
}

/*
Concepts Learned:
- A double pointer (**) is a pointer to another pointer.
- ** declaration means \"pointer to pointer\".
- *c gives the value stored in b (which is address of a).
- **c gives the value stored at the address stored in b (value of a).

Key Points To Remember:
- Single * dereferences once, ** dereferences twice.
- Useful for dynamic 2D arrays and advanced data structures.
- Can have triple pointers (***) and beyond, but rarely used.
- Each * adds one level of indirection.
*/