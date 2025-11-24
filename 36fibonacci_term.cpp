// Calculates specific Fibonacci term using recursive approach
#include<iostream>
using namespace std;

// Recursive function to find nth Fibonacci number
int fib(int n){
    if(n==0) return 0;              // Base case: F(0) = 0
    else if(n==1 || n==2) return 1; // Base case: F(1) = F(2) = 1
    else return fib(n-1)+fib(n-2);  // Recursive case: F(n) = F(n-1) + F(n-2)
}

int main(){
    int n;
    cout<<"Enter the value of n: ";
    cin>>n;
    cout<<n<<"th term in the fibonacci sequence is: "<<fib(n);
    return 0;
}

/*
Concepts Learned:
- Recursive approach to find a specific Fibonacci term.
- Function calls itself twice per call (binary recursion).
- Multiple base cases ensure recursion stops properly.
- Direct implementation of mathematical definition.

Key Points To Remember:
- Recursive Fibonacci is elegant but inefficient (exponential time complexity).
- Same values are calculated multiple times (overlapping subproblems).
- For large n, this becomes very slow compared to iterative approach.
- Can be optimized using memoization (storing calculated values).
*/