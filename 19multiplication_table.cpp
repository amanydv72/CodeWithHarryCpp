// Practical example: generating a multiplication table using do-while loop
#include<iostream>
using namespace std;

int main(){
    int n;
    cout<<"Enter the value of n to get it's multiplication table: ";
    cin>>n;
    
    int i=1;
    do{
        // Print n multiplied by i for each iteration
        cout<<n<<"X"<<i<<"="<<(n*i)<<endl;
        i++;
    }while(i<=10);  // Generate table from 1 to 10
}

/*
Concepts Learned:
- Loops can be used to generate patterns or tables.
- do-while ensures the table prints at least once.
- You can perform calculations inside the output statement.
- i is used as a counter to generate sequential multiplication.

Key Points To Remember:
- Loops make repetitive tasks easy (imagine writing 10 cout statements!).
- The loop variable (i) can be used in calculations.
- This pattern can be modified for any mathematical table.
- Good example of combining user input with loop logic.
*/