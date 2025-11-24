// Demonstrates enumerations - user-defined data types with named integer constants
#include<iostream>
using namespace std;

int main(){
    // enum assigns integer values (0, 1, 2, ...) to names
    enum tomodachi {Niki, Chirag, Aryaman};
    // enum creates a new data type named 'tomodachi'
    // By default: Niki=0, Chirag=1, Aryaman=2
    
    cout<<Niki<<endl;             // Prints 0
    cout<<Chirag<<endl;           // Prints 1
    cout<<Aryaman<<endl<<endl;    // Prints 2

    cout<<sizeof(Niki)<<endl;              // Returns integer type size (4 bytes)
    cout<<sizeof(tomodachi)<<endl<<endl;   // Returns integer type size
    
    // Create variables of type 'tomodachi'
    tomodachi m1 = Niki;
    tomodachi m2 = Chirag;
    tomodachi m3 = Aryaman;
    cout<<m1<<endl;            // Prints 0
    cout<<m2<<endl;            // Prints 1
    cout<<m3<<endl<<endl;      // Prints 2

    cout<<sizeof(m1)<<endl;    // Returns integer type size

    return 0;
}

/*
Concepts Learned:
- enum creates a custom data type with named integer constants.
- By default, values start at 0 and increment by 1.
- Enums make code more readable (use names instead of magic numbers).
- enum values are stored as integers.

Key Points To Remember:
- Default values: first=0, second=1, third=2, etc.
- You can assign custom values: enum Day {Mon=1, Tue=2, ...}
- Enums improve code clarity and reduce errors from wrong numbers.
- Commonly used for states, days of week, menu options, etc.
*/