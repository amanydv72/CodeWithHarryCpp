// Destructor - automatic cleanup function called when object is destroyed
#include<iostream>
using namespace std;
// Destructor is called implicitly by compiler (automatically)
// Destructor neither takes an argument nor returns any value
int count = 0;      // Global variable to track number of objects

class num{
    int a;
    public:
        num(){      // Constructor - called when object is created
            count++;
            cout<<"Constructor called for object number "<<count<<endl;
        }
        ~num(){     // Destructor - called when object is destroyed
            // Syntax: ~ClassName()
            // Same name as class with tilde (~) prefix
            cout<<"Destructor called for object number "<<count<<endl;
            count--;
        }
};

int main(){
    cout<<"Inside main function"<<endl;
    cout<<"Creating three objects"<<endl;
    num a, b, c;    // Constructor called 3 times (count becomes 3)
    cout<<"Creating a fourth and fifth object"<<endl;
    // Objects and variables created within a block only exist within that block
    {
        num d, e;   // Constructor called 2 more times (count becomes 5)
        // Destructor automatically called for d and e before leaving this block
        // Order: e destroyed first (created last), then d (LIFO - Last In First Out)
    }   // Block ends - e and d destroyed here
    // Destructor will be automatically called for a, b, c before leaving main function
    return 0;
}   // c destroyed first, then b, then a (reverse order of creation)

/*
Concepts Learned:
- Destructor is special function that runs automatically when object is destroyed.
- Syntax: ~ClassName() - tilde (~) followed by class name.
- No return type, no parameters, cannot be overloaded.
- Called when: (1) Object goes out of scope (2) Program ends (3) delete is called.
- Destruction order: Reverse of construction (LIFO - Last In First Out).
- Used for cleanup: freeing memory, closing files, releasing resources.

Key Points To Remember:
- Automatic - you never call destructor explicitly.
- Only one destructor per class (no overloading).
- Block scope: objects destroyed when } is reached.
- Critical for preventing resource leaks (memory, file handles, etc.).
- Objects created last are destroyed first.
- Every constructor call is eventually matched by a destructor call.
*/