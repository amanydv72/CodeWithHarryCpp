// Demonstrates while loop - repeats while a condition is true
#include<iostream>
using namespace std;

int main(){
    int n;
    cout<<"Enter the value of n: ";
    cin>>n;
    
    int i=1;    // Initialize counter before the loop
    while(i<=n){    // Loop continues while condition is true
        cout<<i<<endl;
        i++;        // Increment counter inside the loop
    }
}

/*
Concepts Learned:
- while loop repeats code as long as the condition is true.
- Condition is checked BEFORE each iteration.
- If condition is false initially, loop body never executes.
- Counter variable must be updated inside the loop to avoid infinite loops.

Key Points To Remember:
- while loops are best when you don't know exact number of iterations.
- Always ensure the condition will eventually become false.
- Forgetting to update the counter causes an infinite loop.
- while is more flexible than for, but requires manual counter management.
*/