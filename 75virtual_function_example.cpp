// Virtual function example - polymorphism with video and text tutorials
#include<iostream>
using namespace std;

// Base class for Code With Harry tutorials
class cwh{
    protected:
        string title;
        float rating;
    public:
        cwh(string s, float r){         // Constructor
            title = s;
            rating = r;
        }
        virtual void display(){         // Virtual function - enables polymorphism
            cout<<"Display of base class called."<<endl;
        }
};

// Derived class 1: Video tutorials
class cwhVid: public cwh{
    float vidlen;
    public:
        cwhVid(string s, float r, float vl): cwh(s,r){      // Constructor with initialization list
            vidlen = vl;
        }
        void display(){     // Overrides base class virtual function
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
        cwhText(string s, float r, int wc): cwh(s,r){       // Constructor with initialization list
            words = wc;
        }
        void display(){     // Overrides base class virtual function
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

    cwhVid V(titleV, rV, length);       // Create video tutorial object
    // V.display();
    cwhText T(titleT, rT, words);       // Create text tutorial object
    // T.display();

    // Array of base class pointers - polymorphism in action!
    cwh *basePTR[2];  // Base class pointers
    basePTR[0] = &V;    // Base pointer pointing to derived class cwhVid object
    basePTR[1] = &T;    // Base pointer pointing to derived class cwhText object
    
    // KEY: Because display() is virtual, derived class versions are called
    basePTR[0]->display();      // Calls cwhVid::display() (not cwh::display())
    basePTR[1]->display();      // Calls cwhText::display() (not cwh::display())
    
    // Without 'virtual': Both would call cwh::display() (base class version)
    // With 'virtual': Each calls appropriate derived class version (polymorphism!)
    
    // If derived class doesn't override display(), base class virtual function is used
    return 0;
}

/*
Rules for Virtual Functions:
1. They cannot be static (virtual applies to instance methods).
2. They are accessed by object pointers (for polymorphism).
3. Virtual functions can be a friend of another class.
4. A virtual function in base class might not be used (if all derived classes override).
5. If virtual function defined in base, no necessity to redefine in derived (optional override).
*/

/*
Concepts Learned:
- Virtual functions enable runtime polymorphism.
- Array of base pointers can point to different derived class objects.
- Each pointer calls appropriate derived class function (dynamic dispatch).
- Protected members (title, rating) accessible in derived classes.
- Constructors in derived classes call base class constructor using initialization list.
- Real-world example: Different tutorial types with common interface.

Key Points To Remember:
- Virtual keyword in base class enables polymorphic behavior.
- Base class pointer array can hold different derived class objects.
- Each object invokes its own version of virtual function.
- Useful for managing heterogeneous collections (videos and texts together).
- Runtime decision: function called depends on actual object type, not pointer type.
- Enables writing generic code that works with multiple derived types.
*/