// Demonstrates recursion - a function calling itself to solve a problem
#include<iostream>
using namespace std;

// Recursive function to calculate factorial
int fact(int a){
    if(a==0){
        return 1;        // Base condition - stops the recursion
    }
    else{
        return a*fact(a-1);     // Recursive call - function calls itself with smaller value
    }
    // How it works: fact(5) = 5 * fact(4) = 5 * 4 * fact(3) ... = 5*4*3*2*1
}

int main(){
    int a;
    cout<<"Enter a number to get it's factorial: ";
    cin>>a;
    cout<<"Sore no factorial ga: "<<fact(a);
    return 0;
}

/*
Concepts Learned:
- Recursion is when a function calls itself to solve a problem.
- Must have a base condition to stop recursion (prevents infinite loop).
- Each recursive call works on a smaller/simpler version of the problem.
- Factorial is a classic recursion example: n! = n * (n-1)!

Key Points To Remember:
- Always have a base case to stop recursion.
- Recursion uses the call stack - too many calls can cause stack overflow.
- Some problems are naturally recursive (factorials, Fibonacci, tree traversal).
- Alternative: iteration (loops) - uses less memory but may be less intuitive.
*/