// Demonstrates arrays - collection of elements of same data type
#include<iostream>
using namespace std;

int main(){
    // Method 1: Declare array with size, then assign values
    int mathsMarks[4];      // Must define array size in square brackets
    mathsMarks[0] = 56;     // Array indexing starts at 0
    mathsMarks[1] = 54;
    mathsMarks[2] = 58;
    mathsMarks[3] = 57;
    cout<<"The maths marks are:"<<endl;
    cout<<mathsMarks[0]<<endl;
    cout<<mathsMarks[1]<<endl;
    cout<<mathsMarks[2]<<endl;
    cout<<mathsMarks[3]<<endl;

    // Method 2: Initialize array with values (size auto-determined)
    int scienceMarks[] = {44, 45, 46 , 48};
    // Size is determined by the number of values in curly brackets
    cout<<"The science marks are:"<<endl;
    cout<<scienceMarks[0]<<endl;
    cout<<scienceMarks[1]<<endl;
    scienceMarks[2] = 47;       // Values at any position can be changed
    cout<<scienceMarks[2]<<endl;
    cout<<scienceMarks[3]<<endl;

    // Method 3: Empty array initialization
    cout<<"The english marks are:"<<endl;
    int n=4;
    int englishMarks[n] = {};   // Creates an array with n elements, all set to 0
    for(int i=0; i<n; i++){
        cout<<englishMarks[i]<<endl;    // Prints 0 for n=4 times
        // If loop runs beyond array size, accessing that index gives garbage value
    }
    return 0;
}

/*
Concepts Learned:
- Arrays store multiple values of the same data type in contiguous memory.
- Array indexing starts at 0 (first element is arr[0]).
- Three ways to declare arrays: with size, with initialization, or empty.
- Array elements can be accessed and modified using index.

Key Points To Remember:
- Array size must be known at compile time (or use dynamic allocation).
- Accessing index beyond array size causes undefined behavior.
- Arrays are zero-indexed: for size n, valid indices are 0 to n-1.
- Empty array initialization {} sets all elements to 0.
*/