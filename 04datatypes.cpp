// Demonstrates different data types in C++
#include <iostream>
using namespace std;

int main(){
    int a=3, b=5;               // Integer: whole numbers
    char c='m';                 // Character: single letter or symbol
    float d=3.3;                // Float: decimal numbers (less precise)
    bool isTrue = true, isFalse = false;    // Boolean: true or false values
    
    cout<<a<<b<<"\n";   // Prints values of a and b without space, then breaks line
    
    // \n is used to create a new line (line break)
    cout<<"The value of int a is "<<a<<".\nThe value of int b is "<<b<<".\n";
    // Prints values with proper sentences and line breaks
    
    cout<<"The value of char c is "<<c<<".\n";
    cout<<"The value of float d is "<<d<<".\n";
    
    // Boolean values print as 1 (true) or 0 (false)
    cout<<"The value of bool isTrue is "<<isTrue<<".\nThe value of bool isFalse is "<<isFalse<<".\n";
}

/*
Concepts Learned:
- int: stores whole numbers (no decimals).
- char: stores a single character in single quotes.
- float: stores decimal numbers with limited precision.
- bool: stores true (1) or false (0) values.
- \n creates a line break in the output.

Key Points To Remember:
- Each data type uses different amounts of memory.
- Booleans print as 1 for true and 0 for false.
- Use the right data type for your data to save memory and avoid errors.
- Characters use single quotes 'a', strings use double quotes "hello".
*/