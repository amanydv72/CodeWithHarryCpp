// Practical example: swapping private data between objects of different classes using friend function
#include<iostream>
using namespace std;

class c2;       // Forward declaration

class c1{
    int data1;
    public:
        void setData(int value){
            data1 = value;
        }
        void dispData(){
            cout<<data1;
        }
        friend void swap (c1 &a, c2 &b);    // Friend function with reference parameters
};

class c2{
    int data2;
    public:
        void setData(int value){
            data2 = value;
        }
        void dispData(){
            cout<<data2;
        }
        friend void swap (c1 &a, c2 &b);    // Same friend declared here too
};

// Friend function swaps private data between two different class objects
void swap(c1 &a, c2 &b){
    int temp = a.data1;         // Access private data1 of c1
    a.data1 = b.data2;          // Access private data2 of c2
    b.data2 = temp;
    // References used so changes affect original objects
}

int main(){
    c1 a; c2 b;
    a.setData(7);
    b.setData(8);
    cout<<"Before swap: a=";
    a.dispData();
    cout<<" and b=";
    b.dispData();
    
    swap(a,b);      // Swap data between objects of different classes
    
    cout<<endl<<"After swap: a=";
    a.dispData();
    cout<<" and b=";
    b.dispData();
    return 0;
}

/*
Concepts Learned:
- Friend functions can modify private members of multiple classes.
- Reference parameters (&) allow function to modify original objects.
- Useful for operations that don't logically belong to one specific class.
- Shows practical use of friend functions for cross-class operations.

Key Points To Remember:
- Use references (&) to modify original objects, not copies.
- Friend function must be declared in all classes it accesses.
- Friend functions provide flexibility but break encapsulation if overused.
- Common use: operations involving objects of different, unrelated classes.
*/