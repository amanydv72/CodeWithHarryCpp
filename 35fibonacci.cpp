// Demonstrates Fibonacci sequence generation using iterative approach
#include<iostream>
using namespace std;

// Function to print Fibonacci series up to n terms
void fibonacci(int n){
    int a = 0, b = 1, c = 1;    // Initialize first three terms
    for(int i=1; i<=n; i++){
        cout<<c<<", ";      // Print current term
        c = a+b;            // Calculate next term (sum of previous two)
        a=b;                // Shift values: a becomes b
        b=c;                // b becomes c
    }
    // Sequence: 0, 1, 1, 2, 3, 5, 8, 13, 21, ...
}

int main(){
    int n;
    cout<<"Enter the value of n: ";
    cin>>n;
    cout<<"Fibonacci series upto "<<n<<"th term is:\n0, ";
    fibonacci(n);   // Print remaining n terms
    return 0;
}

/*
Concepts Learned:
- Fibonacci sequence: each term is sum of previous two terms.
- Iterative approach uses a loop (more efficient than recursion).
- Uses three variables to track current and previous terms.
- Formula: F(n) = F(n-1) + F(n-2), with F(0)=0, F(1)=1.

Key Points To Remember:
- Sequence starts: 0, 1, 1, 2, 3, 5, 8, 13, 21, 34, ...
- Iterative solution is faster and uses less memory than recursive.
- Variables are shifted each iteration: old b becomes new a, old c becomes new b.
- Found in nature (spiral patterns, plant growth, etc.).
*/