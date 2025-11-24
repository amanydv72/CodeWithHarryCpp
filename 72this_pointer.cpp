// This pointer - implicit pointer to the object that invokes member function
#include<iostream>
using namespace std;

// 'this' is a pointer which points to the object that invokes the member function

class A{
    int a;
    public:
        void setData(int a){
            // a = a;       // ERROR: Ambiguous - which 'a' is which?
            // Left 'a' could be parameter or member, right 'a' could be parameter or member
            // Result: garbage value because parameter 'a' assigned to itself
            
            this->a = a;    // CORRECT way
            // this->a refers to member variable
            // 'a' (right side) refers to parameter
            // 'this' is pointer to current object, so this->a is the object's member 'a'
        }
        void getData(){
            cout<<"The value of a is "<<a<<endl;
        }
};

int main(){
    A obj;
    obj.setData(3);     // Inside setData, 'this' points to 'obj'
    obj.getData();
    return 0;
}

/*
Concepts Learned:
- 'this' is implicit pointer available in every non-static member function.
- Points to the object that called the function.
- Used to resolve ambiguity when parameter and member have same name.
- Syntax: this->memberName to access member through pointer.
- 'this' is automatically passed by compiler, you don't declare it.
- this->a means: the 'a' that belongs to this object.

Key Points To Remember:
- this is a pointer, so use arrow (->) operator: this->member.
- Automatically available in all member functions (except static).
- When parameter name == member name, use this-> to distinguish.
- Without this: a = a assigns parameter to itself (garbage value).
- With this: this->a = a assigns parameter to member (correct).
- Type of 'this': const ClassName* (pointer to current object).
- Can return *this to return current object (for chaining).
*/