// Demonstrates default arguments - parameters with pre-assigned values
#include<iostream>
using namespace std;

// rate has a default value of 1.04 - used when no value is passed
int SI(int money, float rate=1.04){     
    return (money*rate)/100;
}
// Default arguments allow calling function without passing all parameters
// If you pass a value, it overrides the default
// Default arguments must always be at the END (after regular parameters)

int main(){
    int money = 100000;
    float rateSpecialCases=1.08;
    
    // Call without passing rate - uses default value 1.04
    cout<<"If you have Rs."<<money<<". You'll get an SI of Rs."<<SI(money)<<" in a year."<<endl;
    
    // Call with rate - overrides the default value
    cout<<"Mr.Special Case, you have Rs."<<money<<". So you'll get an SI of Rs."<<SI(money, rateSpecialCases)<<" in a year."<<endl;
    
    return 0;
}

/*
Concepts Learned:
- Default arguments have pre-assigned values in function declaration.
- If argument is not passed, default value is used automatically.
- Passing a value overrides the default.
- Default parameters must be rightmost in the parameter list.

Key Points To Remember:
- Syntax: returnType funcName(type param1, type param2 = defaultValue)
- Default arguments must come after all required arguments.
- Makes functions more flexible - fewer overloads needed.
- Common use: optional parameters like rates, flags, or configuration values.
*/