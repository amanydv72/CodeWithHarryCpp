// Array of objects using pointer - another approach
#include<iostream>
using namespace std;

class test{
    int a, b;
    static int count;       // Static counter shared by all objects
    public:
        void set_data(int x, int y){
            a = x;
            b = y;
        }
        void get_data(){
            cout<<"The value of a"<<count<<" is "<<a<<endl;
            cout<<"The value of b"<<count<<" is "<<b<<endl<<endl;
            count++;
        }
};
int test :: count = 1;

int main(){
    // Dynamically allocate array of 4 objects
    test *ptr = new test[4];
    
    // Method 1: Using arrow operator with base pointer
    ptr->set_data(3,4);         // Same as: ptr[0].set_data(3,4);
    ptr->get_data();            // Same as: ptr[0].get_data();
    
    // Method 2: Pointer arithmetic with arrow operator
    (ptr+1)->set_data(5,6);     // Same as: (ptr[1]).set_data(5,6);
    (ptr+1)->get_data();        // Same as: (ptr[1]).get_data();
    
    // Method 3: Mix of pointer arithmetic and arrow
    (ptr+2)->set_data(7,8);     // Same as: ptr[2].set_data(7,8);
    (ptr+2)->get_data();        // Same as: ptr[2].get_data();
    
    // Method 4: Pointer arithmetic
    (ptr+3)->set_data(9,5);     // Same as: (ptr[3]).set_data(9,5);
    (ptr+3)->get_data();        // Same as: (ptr[3]).get_data();
    
    return 0;
}

/*
Concepts Learned:
- Array of objects can be created dynamically: ClassName *ptr = new ClassName[size];
- Three equivalent ways to access array elements:
  1. ptr[i].function()
  2. (ptr+i)->function()
  3. (*(ptr+i)).function()
- Pointer arithmetic: ptr+1 points to next object in array.
- Arrow operator (->) works with pointers: ptr->func() = (*ptr).func()

Key Points To Remember:
- ptr points to first element (ptr[0]).
- ptr+i points to i-th element (ptr[i]).
- Array notation ptr[i] is syntactic sugar for *(ptr+i).
- Arrow operator: ptr->member means (*ptr).member.
- All these are equivalent: ptr[1].set_data(), (ptr+1)->set_data(), (*(ptr+1)).set_data()
- Static members (count) shared by all objects in array.
*/