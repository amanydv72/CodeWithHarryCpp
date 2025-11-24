// Demonstrates continue statement - skips current iteration and moves to next
#include<iostream>
using namespace std;

int main(){
    for(int i=1; i<=40; i++){
        if(i==2) continue;     // Skip the rest of this iteration when i equals 2
        cout<<i<<endl;         // This line is skipped when i==2
    }
    // continue skips the remaining code in the loop and goes to next iteration
    // Output will be 1, 3, 4, 5, ... (2 is skipped)
    return 0;
}

/*
Concepts Learned:
- continue statement skips the rest of the current loop iteration.
- Unlike break, continue doesn't exit the loop - it just jumps to the next iteration.
- Code after continue (in that iteration) is not executed.
- Loop continues with the next value.

Key Points To Remember:
- break exits the loop completely, continue skips to next iteration.
- Useful for skipping specific values or conditions.
- In for loops, the increment (i++) still happens before next iteration.
- Can make code cleaner by avoiding nested if-else statements.
*/