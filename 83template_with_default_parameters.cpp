#include<iostream>
using namespace std;
// Template with DEFAULT parameters
// If type is not specified, default type will be used
template <class T1=int, class T2=float, class T3=char>     // Default values assigned
// T1 defaults to int, T2 defaults to float, T3 defaults to char
class cls{
    T1 data1;           // Type T1 (default: int)
    T2 data2;           // Type T2 (default: float)
    T3 data3;           // Type T3 (default: char)
    public:
        cls(T1 a, T2 b, T3 c){      // Constructor taking three parameters
            data1=a;
            data2=b;
            data3=c;
        }
        void print(){               // Function to display all three members
            cout<<data1<<endl<<data2<<endl<<data3<<endl;
        }
};

int main(){
    cls <>obj1(2,3.3,'a');     // Using default types (int, float, char)
    // Angular brackets are EMPTY - means use all default types
    obj1.print();              // Displays: 2, 3.3, a
    
    cls <char,char,char>obj2('b','a','c');      // Replacing ALL default types with char
    // All three parameters are now char instead of int, float, char
    obj2.print();              // Displays: b, a, c
    
    cls <char,char>obj3('h','i','o');           // Replacing FIRST TWO defaults
    // T1=char (replacing int), T2=char (replacing float), T3=char (default)
    // Third parameter uses default char type
    obj3.print();              // Displays: h, i, o
    return 0;
}

/*
Concepts Learned:
1. Template parameters can have default values
2. Syntax: template <class T1=int, class T2=float>
3. Default parameters are used when types are not specified
4. Can leave angular brackets empty <> to use all defaults
5. Can specify some types and leave others as default
6. Defaults are assigned from left to right

Key Points To Remember:
1. Default template parameters provide flexibility
2. Empty brackets <> means use all default types
3. Can override some defaults: <char, char> overrides first two
4. Cannot skip middle parameters - must specify from left to right
5. Default parameters must be at the end in declaration
6. Very useful when one type is most commonly used
*/