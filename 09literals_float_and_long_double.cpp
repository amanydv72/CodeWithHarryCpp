// Explains float and long double literals in C++
#include<iostream>
using namespace std;

int main(){
    float d = 34.4;
    long double e = 34.4;
    cout<<"The value of float d is "<<d<<endl<<"The value of long double e is "<<e<<endl;
    
    // What datatype is the literal 34.4 in this program?
    // Answer: it's a DOUBLE by default!
    // In C++, any floating point number without a suffix is treated as double.

    // To specify different types, use suffixes:
    // For float: 34.4f or 34.4F
    // For long double: 34.4l or 34.4L

    cout<<"The sizeof 34.4  is: "<<sizeof(34.4)<<endl;       // Returns size of double (8 bytes)
    cout<<"The sizeof 34.4f is: "<<sizeof(34.4f)<<endl;     // Returns size of float (4 bytes)
    cout<<"The sizeof 34.4F is: "<<sizeof(34.4F)<<endl;     // Returns size of float (4 bytes)
    cout<<"The sizeof 34.4l is: "<<sizeof(34.4l)<<endl;     // Returns size of long double (12-16 bytes)
    cout<<"The sizeof 34.4L is: "<<sizeof(34.4L)<<endl;     // Returns size of long double (12-16 bytes)
    return 0;
}

/*
Concepts Learned:
- By default, decimal numbers like 34.4 are treated as double in C++.
- Use 'f' or 'F' suffix for float literals (34.4f).
- Use 'l' or 'L' suffix for long double literals (34.4L).
- sizeof() operator tells you how many bytes a data type uses.

Key Points To Remember:
- float uses 4 bytes, double uses 8 bytes, long double uses 12-16 bytes.
- More bytes = more precision but more memory usage.
- Suffixes are case-insensitive (f and F work the same).
- Use the appropriate type to balance precision and memory.
*/