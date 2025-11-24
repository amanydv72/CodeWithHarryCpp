// Demonstrates manipulators - special functions that format output
#include<iostream>
#include<iomanip>       // Required to use setw and other manipulators
using namespace std;

int main(){
    int a=7, b=99, c=2233;
    
    // Without setw - values are printed as-is with no spacing
    cout<<"The value of a without setw is: "<<a<<endl;
    cout<<"The value of b without setw is: "<<b<<endl;
    cout<<"The value of c without setw is: "<<c<<endl<<endl;

    // With setw - values are right-aligned within a field of specified width
    cout<<"The value of a with setw is: "<<setw(4)<<a<<endl;  // 4-character wide field
    cout<<"The value of b with setw is: "<<setw(4)<<b<<endl;
    cout<<"The value of c with setw is: "<<setw(4)<<c<<endl;
    // setw(4) reserves 4 spaces, adds padding on left if value is shorter
}

/*
Concepts Learned:
- Manipulators are functions that modify how data is displayed.
- endl is a manipulator that adds a newline and flushes the output buffer.
- setw(n) sets the width of the next output to n characters.
- setw() requires #include<iomanip> header.

Key Points To Remember:
- setw() only affects the very next output item.
- By default, setw() right-aligns the output (adds spaces on left).
- Other useful manipulators: setprecision(), setfill(), left, right.
- Manipulators help create neat, formatted output (like tables).
*/