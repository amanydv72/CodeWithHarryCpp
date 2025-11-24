// Demonstrates switch-case statement for multi-way branching
#include<iostream>
using namespace std;

int main(){
    int a;
    cout<<"Enter an integer from 1 to 4: ";
    cin>>a;
    
    // switch evaluates the variable once and jumps to matching case
    switch(a){
        case 1: cout<<"One desu yo.";
        break;  // break prevents fall-through to next case
        
        case 2: cout<<"Two desu yo.";
        break;
        
        case 3: cout<<"Three desu yo.";
        break;
        
        case 4: cout<<"Four desu yo.";
        break;
        
        default: cout<<"Invalid integer entered.";
        // default executes when no case matches
    }
}

/*
Concepts Learned:
- switch-case is an alternative to multiple if-else if statements.
- Each case represents one possible value of the variable.
- break statement exits the switch block after a case executes.
- default case handles values that don't match any case.

Key Points To Remember:
- Without break, execution "falls through" to the next case.
- switch works with int, char, and enum (not strings or floats).
- switch is often cleaner than many if-else statements.
- default is optional but recommended for handling unexpected values.
*/