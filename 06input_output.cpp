// Shows how to take input from user and display output
#include<iostream>
using namespace std;

int main(){
    int a, b;
    cout<<"Enter the value of int a: ";     // '<<' is the insertion operator (output)
    cin>>a;     // '>>' is the extraction operator (input) - reads user input
    
    cout<<"Enter the value of int b: ";     // '<<' is the insertion operator
    cin>>b;     // '>>' is the extraction operator
    
    cout<<"The value of their sum is: "<<a+b;   // Calculate and display the sum
    return 0;
}

/*
Concepts Learned:
- cin (console input) is used to take input from the user.
- >> is the extraction operator that gets data from cin.
- cout (console output) is used to display output to the user.
- << is the insertion operator that sends data to cout.

Key Points To Remember:
- << is used for output (cout << data).
- >> is used for input (cin >> variable).
- The direction of arrows shows data flow.
- cin waits for the user to type and press Enter.
- You can perform calculations directly in cout statements.
*/