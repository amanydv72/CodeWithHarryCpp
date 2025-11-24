// Another multiple inheritance calculator example with trigonometric functions
#include<iostream>
#include<cmath>
using namespace std;

// Base class 1: Simple calculator for basic operations
class simpleC{
    float a, b;
    public:
        void get_data_simple(){
            cout<<"Enter the value of a and b:\n";
            cin>>a>>b;
        }
        void performOps_simple(){
            cout<<"The value of a+b is "<<a+b<<endl;
            cout<<"The value of a-b is "<<a-b<<endl;
            cout<<"The value of a*b is "<<a*b<<endl;
            cout<<"The value of a/b is "<<a/b<<endl;
        }
};

// Base class 2: Scientific calculator for trigonometric functions
class scientificC{
    float a, b;
    public:
        void get_data_scientific(){
            cout<<"Enter the value of a and b:\n";
            cin>>a>>b;
        }
        void performOps_scientific(){
            // Trigonometric functions (angles in radians)
            cout<<"The value of cos(a) is "<<cos(a)<<endl;
            cout<<"The value of cos(b) is "<<cos(b)<<endl;
            cout<<"The value of sin(a) is "<<sin(a)<<endl;
            cout<<"The value of sin(b) is "<<sin(b)<<endl;
        }
};

// Hybrid calculator inheriting from both simple and scientific calculators
class hybridC: public simpleC, public scientificC{};

int main(){
    hybridC h;
    // Perform simple calculations
    h.get_data_simple();
    h.performOps_simple();
    
    // Perform scientific calculations
    h.get_data_scientific();
    h.performOps_scientific();
    return 0;
}

/*
Concepts Learned:
- Multiple inheritance allows combining different calculator functionalities.
- Each base class has its own data members (a, b in both classes).
- No conflict because they're in separate class scopes.
- Trigonometric functions (sin, cos) from cmath library work with radians.
- Object 'h' can call methods from both base classes.

Key Points To Remember:
- Multiple inheritance: class Hybrid : public Base1, public Base2 { };
- Empty derived class still gets all functionality from base classes.
- Each base class maintains its own data independently.
- cos() and sin() take angle in radians, not degrees.
- Useful for creating feature-rich classes by combining simpler ones.
*/