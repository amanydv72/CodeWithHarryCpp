// Demonstrates do-while loop - executes at least once before checking condition
#include<iostream>
using namespace std;

int main(){
    int n;
    cout<<"Enter the value of n: ";
    cin>>n;
    
    int i=1;
    do{     
        // do-while loop executes at least once, regardless of condition
        cout<<i<<endl;
        i++;
    }while(i<=n);   // Condition is checked AFTER each iteration
}

/*
Concepts Learned:
- do-while loop executes the code first, then checks the condition.
- Guarantees at least one execution, even if condition is initially false.
- Condition is checked at the END of each iteration.
- Useful when you need to run code at least once.

Key Points To Remember:
- Main difference from while: condition checked AFTER execution.
- Always runs at least once, even if condition is false.
- Semicolon after while(condition); is required.
- Good for menus or input validation (run once, then repeat if needed).
*/