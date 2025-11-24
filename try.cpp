#include<iostream>
using namespace std;

int main(){
    int a;
    cin>>a;                 // Taking input from user
    
    try{
        // TRY BLOCK: Code that might throw an exception
        if(a==0){           // Checking if number is zero
            throw 'Z';      // Throwing character exception
            // throw statement sends an exception to catch block
        }
        if(a<0){            // Checking if number is negative
            throw a;        // Throwing integer exception
            // throw sends the value of 'a' to catch block
        }
        // If no exception is thrown, this line executes
        cout<<a<<" is the number.";
    }
    catch(char){
        // CATCH BLOCK for character exceptions
        // This catches the 'Z' thrown when a==0
        cout<<"Zero is the number.";
    }
    catch(int){
        // CATCH BLOCK for integer exceptions
        // This catches the integer thrown when a<0
        cout<<a<<" is the number.";
    }
    // If exception is caught, program continues after catch blocks
    // If exception is not caught, program terminates
    
    return 0;
}

/*
Concepts Learned:
1. Exception handling uses try-catch blocks
2. try block contains code that might throw exceptions
3. throw statement sends exception to appropriate catch block
4. catch blocks handle different types of exceptions
5. Can throw different data types (char, int, string, objects, etc.)
6. Multiple catch blocks can handle different exception types
7. Program continues after exception is handled

Key Points To Remember:
1. Syntax: try { risky code } catch(type) { handler }
2. throw keyword sends exception to catch block
3. Catch block type must match thrown exception type
4. Can have multiple catch blocks for different types
5. If exception is not caught, program crashes
6. Exception handling prevents program from crashing unexpectedly
7. Very useful for error handling and input validation
*/