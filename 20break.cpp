// Demonstrates break statement - exits a loop prematurely
#include<iostream>
using namespace std;

int main(){
    for(int i=1; i<=40; i++){
        if(i==3) break;     // Exit the loop immediately when i equals 3
        cout<<i<<endl;
    }
    // Loop will only print 1 and 2, then break out
    return 0;
}

/*
Concepts Learned:
- break statement immediately exits the current loop.
- Code after break inside the loop is not executed.
- Execution continues with code after the loop.
- Useful for exiting loops when a certain condition is met.

Key Points To Remember:
- break only exits the innermost loop it's in (in nested loops).
- Often used with if statements to exit based on conditions.
- Different from return (which exits the entire function).
- Makes loops more flexible by allowing early termination.
*/