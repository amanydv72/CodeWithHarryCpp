// Practical example: Using parametrized constructor to calculate distance between points
#include<iostream>
#include<cmath>
using namespace std;
// Constructor has same name as its class
// Define a function inside a class with same name as class and without return type
// That function becomes a constructor

class point{
    int x, y;
    static int a;               // Static integer to track point number
    public:     // Constructors must always be declared in public section
        point(int a, int b){    // Parametrized constructor - same name as class
        // No return type        // Takes parameters to initialize coordinates
            x = a;
            y = b;
        }
        void disp(){
            cout<<"The point p"<<a<<" is: ("<<x<<","<<y<<")"<<endl;
            a++;                // Increment static counter for next point
        }
        friend void distance(point p1, point p2);   // Friend function to access private data
};
int point :: a = 1;             // Initializing the static integer

// Friend function to calculate distance between two points
void distance(point p1, point p2){
    int X, Y, D;
    X = pow((p1.x-p2.x),2);     // (x1 - x2)^2
    Y = pow((p1.y-p2.y),2);     // (y1 - y2)^2
    D = pow((X+Y),(0.5));       // √((x1-x2)^2 + (y1-y2)^2)
    cout<<"And the integer distance between them is: "<<D;
}

int main(){
    point p1(3,2), p2(9,7);     // Constructor initializes both points
    p1.disp(), p2.disp();       // Display coordinates
    distance(p1,p2);            // Calculate distance
    return 0;
}

/*
Concepts Learned:
- Parametrized constructor makes object initialization easy and clean.
- Static member variable (a) is shared by all objects to track point numbers.
- Friend function can access private members to calculate distance.
- Using pow() from cmath library for mathematical calculations.
- Distance formula: √((x1-x2)² + (y1-y2)²)

Key Points To Remember:
- Constructor ensures each point has valid (x,y) coordinates from creation.
- Static members are class-level, not object-level.
- Friend functions needed when operations require private data from multiple objects.
- Parametrized constructors eliminate need for separate setter functions.
*/