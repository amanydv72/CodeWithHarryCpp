// Dynamic initialization of objects - creating objects first, then initializing them with values later
#include<iostream>
using namespace std;

class deposit{
    int principal;
    float rateOfInterest;
    int years;
    float resultSum;
    public:
        deposit(){}     // Default constructor (does nothing)
        // This default constructor is crucial for dynamic initialization
        // Allows creating objects without arguments initially
        // These objects will be assigned values later dynamically

        deposit(int p, float r, int y);     // For decimal rate (e.g., 0.04)
        deposit(int p, int R, int y);       // For percentage rate (e.g., 4)

        void show(){
            cout<<"The result sum for Rs "<<principal<<", "<<rateOfInterest<<" interest and "<<years<<" years is: "<<resultSum<<endl;
        }
};

// Constructor implementation for decimal rate
deposit :: deposit(int p, float r, int y){
    principal = p;
    rateOfInterest = r;
    years = y;
    resultSum = principal;
    // Calculate compound interest
    for(int i=0; i<y; i++){
        resultSum = resultSum * (1+rateOfInterest);     // Each year: amount × (1 + rate)
    }
}

// Constructor implementation for percentage rate
deposit :: deposit(int p, int R, int y){
    principal = p;
    rateOfInterest = float(R)/100;      // Convert percentage to decimal
    years = y;
    resultSum = principal;
    // Calculate compound interest
    for(int i=0; i<y; i++){
        resultSum = resultSum * (1+rateOfInterest);
    }
}

int main(){
    deposit d1, d2, d3;     // Objects created with default constructor (uninitialized)
    int p, y, R;
    float r;

    // d3.show();       // Would show garbage values since d3 is not initialized

    // Dynamic initialization: taking user input and creating initialized object
    cout<<"Enter principal, float rate of interest and years:\n";
    cin>>p>>r>>y;
    d1 = deposit(p, r, y);          // Explicit call - creates temporary object and assigns to d1
    d1.show();

    cout<<"Enter principal, integer rate of interest and years:\n";
    cin>>p>>R>>y;
    d2 = deposit(p, R, y);          // Explicit call - creates temporary object and assigns to d2
    d2.show();

    return 0;
}

/*
Concepts Learned:
- Dynamic initialization: Objects created first, then assigned values later at runtime.
- Need default constructor to create uninitialized objects initially.
- Useful when values are determined at runtime (user input, file reading, etc.).
- Explicit constructor call creates temporary object: deposit(p, r, y).
- That temporary object is assigned to the declared object.

Key Points To Remember:
- Dynamic = values determined during program execution, not at compile time.
- Syntax: obj = ClassName(args); creates temp object and assigns it.
- Must have default constructor if you want to declare objects without immediate initialization.
- Different from direct initialization: deposit d1(p, r, y);
- Useful in interactive programs where values come from user.
*/