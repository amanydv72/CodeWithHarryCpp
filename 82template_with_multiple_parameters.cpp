#include<iostream>
using namespace std;
// Template with MULTIPLE parameters
// Allows different data types for different members in same class
template <class T1, class T2>       // Two template parameters: T1 and T2
class DataPair{
    T1 data1;           // First member of type T1
    T2 data2;           // Second member of type T2
    public:
        DataPair(T1 a, T2 b){       // Constructor taking two parameters
            data1 = a;          // Assigning first parameter to data1
            data2 = b;          // Assigning second parameter to data2
        }
        void display(){         // Function to display both data members
            cout<<data1<<endl<<data2<<endl;
        }
};

int main(){
    DataPair <int, float>d1(2, 3.4);            // Example 1: T1=int, T2=float
    // First value 2 is int, second value 3.4 is float
    d1.display();                           // Displays: 2 and 3.4
    
    DataPair <char, float>d2('d', 3.4);         // Example 2: T1=char, T2=float
    // First value 'd' is character, second value 3.4 is float
    d2.display();                           // Displays: d and 3.4
    
    DataPair <int, char>d3(2, 'c');             // Example 3: T1=int, T2=char
    // First value 2 is int, second value 'c' is character
    d3.display();                           // Displays: 2 and c
    return 0;
}

/*
Concepts Learned:
1. Templates can have multiple parameters (T1, T2, T3, etc.)
2. Each parameter can be a different data type
3. Syntax: template <class T1, class T2>
4. Types are specified in same order in angular brackets when creating object
5. Different objects can use completely different type combinations
6. Makes class very flexible to store different type combinations
7. Avoid naming conflicts with standard library (e.g., std::data)

Key Points To Remember:
1. Multiple template parameters are separated by commas
2. Specify types in order: DataPair<int, float> means T1=int, T2=float
3. Can mix any data types: int with char, float with double, etc.
4. Each object can have its own unique type combination
5. Parameters must match the order in template declaration
6. Very useful for pairs, tuples, and data structures with mixed types
7. Choose unique class names to avoid conflicts with standard library functions
*/