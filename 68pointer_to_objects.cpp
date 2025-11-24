// Pointer to objects - using pointers with class objects
#include<iostream>
using namespace std;

class king{
    int a, b;
    static int count;       // Static member shared by all objects
    public:
        void set_data(int i, int j){
            a = i;
            b = j;
        }
        void get_data(){
            cout<<"The value of a"<<count<<" is "<<a<<endl;
            cout<<"The value of b"<<count<<" is "<<b<<endl<<endl;
            count++;
        }
};
int king :: count = 1;      // Initialize static member

int main(){
    king k;
    king *ptr = &k;
    // ptr is a pointer of type 'king' pointing to object 'k'
    (*ptr).set_data(8,9);       // Dereference pointer and call function
    (*ptr).get_data();          // * is dereference operator

    // Using 'new' to create object dynamically
    king *ptr2 = new king;      // Dynamically allocate object on heap
    (*ptr2).set_data(3,4);
    (*ptr2).get_data();

    // Arrow operator (->) - shorthand for (*ptr).
    king *ptr3 = new king;
    ptr3->set_data(5,6);        // Arrow operator: ptr3->function() means (*ptr3).function()
    ptr3->get_data();           // Easier syntax than (*ptr3).get_data()

    // king *ptr4 = new king(4);   // ERROR: No constructor accepting int

    // Copy constructor - create object from existing object
    king *ptr4 = new king(k);   // Create new object as copy of 'k'
    // Same as: king *ptr4 = new king(*ptr);
    (*ptr4).get_data();         // Same as: ptr4->get_data();

    // Array of objects using pointer
    king *ptr5 = new king[3];   // Dynamically allocate array of 3 objects
    ptr5[0].set_data(1,3);
    ptr5[1].set_data(2,4);
    ptr5[2].set_data(3,5);
    ptr5[0].get_data();
    ptr5[1].get_data();
    ptr5[2].get_data();

    return 0;
}

/*
Concepts Learned:
- Pointers can point to objects of class type.
- Syntax: ClassName *ptr = &obj; or ClassName *ptr = new ClassName;
- Access members: (*ptr).function() or ptr->function() (arrow operator).
- Arrow operator (->) is shorthand for dereferencing and accessing member.
- new operator creates object dynamically on heap.
- Can create arrays of objects: ClassName *arr = new ClassName[size];
- Array elements accessed using index: arr[0], arr[1], etc.

Key Points To Remember:
- (*ptr).member and ptr->member are equivalent.
- Arrow operator (->) is preferred (cleaner syntax).
- new creates on heap (manual delete needed), normal declaration creates on stack.
- Static members shared across all objects (count in this example).
- ptr[i] for array elements is same as (ptr+i)->.
- Always delete dynamically allocated memory to avoid leaks.
*/