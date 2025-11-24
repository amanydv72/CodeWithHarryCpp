// Demonstrates for loop - used for repetitive tasks with known iterations
#include<iostream>
using namespace std;

int main(){
    int n;
    cout<<"Enter the value of n: ";
    cin>>n;
    
    // for loop: initialization; condition; increment/decrement
    for(int i=1; i<=n; i++){
        cout<<i<<endl;      // Prints value of i at every iteration
    }
}

/*
Concepts Learned:
- for loop repeats a block of code a specific number of times.
- Structure: for(initialization; condition; update) { code }
- Initialization runs once at the start.
- Condition is checked before each iteration.
- Update runs after each iteration.

Key Points To Remember:
- for loops are best when you know how many times to repeat.
- Variable i is commonly used as the loop counter.
- Loop continues while condition is true.
- i++ increments after each iteration.
*/