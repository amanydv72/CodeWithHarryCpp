// Demonstrates if-else conditional statements for decision making
#include<iostream>
using namespace std;

int main(){
    int a;
    cout<<"Enter your age: ";
    cin>>a;
    
    // if-else allows different code to run based on conditions
    if(a<18){
        cout<<"Lmao";      // Executes if age is less than 18
    }
    else if(a==18){
        cout<<"Lol";       // Executes if age is exactly 18
    }
    else{
        cout<<"Rofl";      // Executes if age is greater than 18
    }
}

/*
Concepts Learned:
- if statement executes code only when a condition is true.
- else if allows testing multiple conditions in sequence.
- else executes when all previous conditions are false.
- Only one block of code executes (the first true condition).

Key Points To Remember:
- Conditions are checked from top to bottom.
- Once a condition is true, remaining conditions are skipped.
- else is optional - you can have just if, or if-else if.
- Use curly braces {} even for single statements (good practice).
*/