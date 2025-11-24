// New and delete keywords - dynamic memory allocation in C++
#include<iostream>
using namespace std;

int main(){
    int i = 3;
    int *ptr = &i;
    cout<<"The value at address ptr is "<<*ptr<<endl;

    // 'new' keyword - dynamically allocate memory at runtime
    int *p1 = new int(4);           // Dynamically allocate integer with value 4
    cout<<"The value at address p1 is "<<*p1<<endl;
    
    float *p2 = new float(5.5);     // Dynamically allocate float with value 5.5
    cout<<"The value at address p2 is "<<*p2<<endl<<endl;

    // Dynamically allocating an array using 'new'
    int *p3 = new int[3];           // Allocate array of 3 integers
    p3[0] = 6;
    p3[1] = 7;
    p3[2] = 8;
    cout<<"The value p3[0] is "<<p3[0]<<endl;
    cout<<"The value p3[1] is "<<p3[1]<<endl;
    cout<<"The value p3[2] is "<<p3[2]<<endl<<endl;

    // 'delete' keyword - free dynamically allocated memory
    delete[] p3;                    // Free the array (use delete[] for arrays)
    // After delete, p3 still points to same address but memory is freed
    // Accessing it now gives unpredictable results (garbage values)
    cout<<"The value p3[0] is "<<p3[0]<<endl;       // Undefined behavior
    cout<<"The value p3[1] is "<<p3[1]<<endl;       // Undefined behavior
    cout<<"The value p3[2] is "<<p3[2]<<endl<<endl; // Undefined behavior

    return 0;
}

/*
Concepts Learned:
- new: Allocates memory dynamically (at runtime) on heap.
- delete: Frees dynamically allocated memory.
- new returns pointer to allocated memory.
- For arrays: use new[] to allocate, delete[] to free.
- For single values: use new, use delete (not delete[]).
- After delete, accessing memory gives undefined behavior.

Key Points To Remember:
- Static allocation: int x; (stack, automatic cleanup)
- Dynamic allocation: int *p = new int; (heap, manual cleanup)
- Syntax: int *ptr = new int(value); or int *arr = new int[size];
- Always free memory: delete ptr; or delete[] arr;
- Forgetting delete causes memory leak (memory not returned to system).
- After delete, pointer still has old address but memory is freed.
- Use delete for single values, delete[] for arrays.
*/