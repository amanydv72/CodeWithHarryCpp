// Constructor with default arguments - one constructor handles multiple initialization cases
#include<iostream>
using namespace std;

class simple{
    int data1;
    int data2;
    int data3;
    public:
        // Constructor with default arguments for b and c
        // Can accept 1, 2, or 3 arguments
        simple(int a, int b=9, int c=8){
            data1=a, data2=b, data3=c;
        }
        void printData();
};

void simple :: printData(){
    cout<<"The data is: "<<data1<<", "<<data2<<" and "<<data3<<endl;
}

int main(){
    simple s1(6, 3, 1);     // All 3 arguments provided - uses 6, 3, 1
    s1.printData();         // The data is: 6, 3 and 1

    simple s2(2, 4);        // 2 arguments provided - uses 2, 4, 8 (c defaults to 8)
    s2.printData();         // The data is: 2, 4 and 8

    simple s3(5);           // 1 argument provided - uses 5, 9, 8 (b and c use defaults)
    s3.printData();         // The data is: 5, 9 and 8
    return 0;
}

/*
Concepts Learned:
- Default arguments in constructors provide flexibility without overloading.
- One constructor can behave like multiple constructors.
- Default values are used only if arguments are not provided.
- Default arguments must appear from right to left in parameter list.

Key Points To Remember:
- Syntax: function(type param1, type param2=default, type param3=default)
- Cannot skip middle arguments: simple(5,,1) is INVALID.
- More efficient than writing multiple overloaded constructors.
- Arguments are filled left to right, defaults used for missing right arguments.
*/