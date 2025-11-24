#include<iostream>
using namespace std;

template <class T>          // Template declaration for class
class data{
    T data1;                // Member variable of type T
    public:
        data(T a){          // Constructor
            data1=a;        // Initializing data1 with parameter
        }
        void display();     // Function declaration (definition is outside class)
};

// Defining member function OUTSIDE the template class
template <class T>          // Template declaration needed again
void data<T> :: display(){  // Syntax: ClassName<T> :: functionName()
    // IMPORTANT: Must write data<T> not just data
    // <T> tells compiler this is a template class member function
    cout<<"lmao "<<data1<<endl;     // Displaying the data member
}

int main(){
    data<int> d1(9);            // Creating object with int type
    d1.display();               // Displays: lmao 9
    
    data<float> d2(9.8);        // Creating object with float type
    d2.display();               // Displays: lmao 9.8
    
    data<char> d3('c');         // Creating object with char type
    d3.display();               // Displays: lmao c
    
    data<string> d4("nigerundayooooo");     // Creating object with string type
    d4.display();               // Displays: lmao nigerundayooooo
    return 0;
}

/*
Concepts Learned:
1. Template class member functions can be defined outside the class
2. Must write template<class T> before outside definition
3. Syntax for outside definition: ClassName<T> :: functionName()
4. <T> after class name is mandatory for template classes
5. Same template class works with int, float, char, string, etc.
6. Each type creates a separate instance of the class at compile time

Key Points To Remember:
1. When defining member function outside, use: template<class T> first
2. Then write: data<T> :: display() - don't forget <T>
3. If you write just data:: display(), it will give error
4. Template must be declared before both class and outside function
5. Can create objects of any type: int, float, char, string, etc.
6. Each different type creates completely separate class code
*/