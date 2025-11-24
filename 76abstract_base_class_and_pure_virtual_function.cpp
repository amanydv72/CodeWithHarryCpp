// Abstract base class and pure virtual function
#include<iostream>
using namespace std;

// Abstract base class - contains at least one pure virtual function
class cwh{
    protected:
        string title;
        float rating;
    public:
        cwh(string s, float r){         // Constructor
            title = s;
            rating = r;
        }
        
        // Pure virtual function - declared with = 0
        // No implementation in base class (do-nothing function)
        virtual void display() = 0;     // Makes cwh an abstract class
};
// Abstract class: Cannot create objects of this class
// Purpose: Define interface that derived classes must implement

// Derived class 1: Video tutorials
class cwhVid: public cwh{
    float vidlen;
    public:
        cwhVid(string s, float r, float vl): cwh(s,r){      // Constructor
            vidlen = vl;
        }
        // MUST override pure virtual function
        void display(){
            cout<<"Display of derived class 1 called:\n";
            cout<<"Vid title: "<<title<<endl;
            cout<<"Vid rating: "<<rating<<endl;
            cout<<"Vid length: "<<vidlen<<" minutes"<<endl;
        }
};

// Derived class 2: Text tutorials
class cwhText: public cwh{
    int words;
    public:
        cwhText(string s, float r, int wc): cwh(s,r){       // Constructor
            words = wc;
        }
        // MUST override pure virtual function
        void display(){
            cout<<"Display of derived class 2 called:\n";
            cout<<"Text title: "<<title<<endl;
            cout<<"Text rating: "<<rating<<endl;
            cout<<"Total words: "<<words<<endl;
        }
};

int main(){
    string titleV="Video", titleT="Text";
    float length=5.46, rV=4.89, rT=4.81;
    int words=433;

    // cwh c("Title", 4.5);     // ERROR: Cannot create object of abstract class

    cwhVid V(titleV, rV, length);
    // V.display();
    cwhText T(titleT, rT, words);
    // T.display();

    // Base class pointers can still point to derived class objects
    cwh *basePTR[2];  // Array of base class pointers
    basePTR[0] = &V;    // Pointing to cwhVid object
    basePTR[1] = &T;    // Pointing to cwhText object
    
    // Calls appropriate derived class function (polymorphism)
    basePTR[0]->display();      // Calls cwhVid::display()
    basePTR[1]->display();      // Calls cwhText::display()
    
    // Abstract base class exists solely for inheritance
    // Pure virtual function exists solely to be overridden in derived classes
    return 0;
}

/*
Concepts Learned:
- Abstract base class: Class with at least one pure virtual function.
- Pure virtual function: Declared with = 0, no implementation in base class.
- Syntax: virtual void functionName() = 0;
- Cannot create objects of abstract class directly.
- Derived classes MUST override all pure virtual functions.
- Abstract class provides interface/contract for derived classes.
- Used when base class shouldn't be instantiated on its own.

Key Points To Remember:
- Abstract class: Has pure virtual function, cannot be instantiated.
- Pure virtual function: virtual returnType funcName() = 0;
- Forces derived classes to provide implementation.
- Useful for defining common interface for different types.
- cwh object cannot exist, but cwh* pointer can point to derived objects.
- If derived class doesn't override pure virtual function, it's also abstract.
- Design pattern: Define what derived classes must do, not how.
*/