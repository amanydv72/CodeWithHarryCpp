#include<iostream>
using namespace std;
// FUNCTION TEMPLATE: Template for functions (not just classes)
// Allows creating generic functions that work with different data types
template<class T1, class T2>        // Template with two parameters
float fAvg(T1 a, T2 b){             // Generic function to calculate average
    float c = (a+b)/2.0;            // Adding both numbers and dividing by 2.0
    // Dividing by 2.0 (float) ensures result is float, not integer division
    return c;                       // Returning the average
}

int main(){
    float avg1 = fAvg(2,3);         // Passing int arguments (T1=int, T2=int)
    // Compiler automatically detects types from arguments passed
    // No need to write: fAvg<int, int>(2, 3)
    cout<<"Niceeeeee\nThe average is "<<avg1<<endl;     // Output: 2.5
    
    float avg2 = fAvg(2.0,3.0);     // Passing float arguments (T1=float, T2=float)
    // Same function works with different data types!
    cout<<"Niceeeeee\nThe average is "<<avg2<<endl;     // Output: 2.5
    return 0;
}

/*
Concepts Learned:
1. Function templates allow generic functions that work with any data type
2. Compiler automatically deduces template parameters from function arguments
3. Syntax: template<class T1, class T2> before function definition
4. No need to explicitly specify types when calling function
5. Same function can handle int, float, double, etc.
6. Return type can be fixed (float) while parameters are generic

Key Points To Remember:
1. Function templates eliminate need for function overloading for different types
2. Type deduction is automatic - compiler figures out T1 and T2 from arguments
3. Can have multiple template parameters in function templates
4. Return type can be template parameter or fixed type
5. Very useful for generic algorithms like sorting, searching, etc.
6. Dividing by 2.0 ensures float division, not integer division
*/