// Initialization list in constructors - alternative syntax to initialize members
#include<iostream>
using namespace std;

/*
Syntax for initialization list in constructors:
Constructor (argument-list) : initialization-section {
    assignment + other codes;
}
*/

class test{
    int a;
    int b;
    public:
        // Valid initialization list examples:
        // test(int i, int j): a(i), b(j)          // a=i, b=j
        // test(int i, int j): a(i), b(i+j)        // a=i, b=i+j
        // test(int i, int j): a(i), b(2+j)        // a=i, b=2+j
        // test(int i, int j): a(i), b(2*j)        // a=i, b=2*j
        // test(int i, int j): a(i), b(i*j)        // a=i, b=i*j
        // test(int i, int j): a(i*j), b(i-j)      // a=i*j, b=i-j
        // test(int i, int j): a(i), b(a+j)        // a=i, b=a+j (works because a initialized first)

        // INVALID example:
        // test(int i, int j): b(j), a(b+j)     // WRONG!
        // Garbage value for 'a': Members initialized in DECLARATION order, not list order
        // 'a' declared first, so initialized first
        // Since 'b' not yet initialized when initializing 'a', b has garbage value
        // So b+j also has garbage value

        // Valid but confusing:
        // test(int i, int j): b(a+i), a(j)     // Valid but not recommended
        // 'a' still initialized first (declaration order), so 'b' gets proper value
        // But confusing because list order doesn't match execution order

        test(int i, int j): a(i), b(j)      // Initialization list syntax
        // Same as writing a = i; and b = j; in constructor body
        // But more efficient for complex types
        {
            cout<<"The value of a is "<<a<<endl;
            cout<<"The value of b is "<<b<<endl;
        }
};

int main(){
    test t(3,4);
    return 0;
}

/*
Concepts Learned:
- Initialization list: Alternative way to initialize member variables in constructor.
- Syntax: Constructor(params) : member1(value1), member2(value2) { }
- Members initialized in DECLARATION order, not initialization list order.
- More efficient than assignment in constructor body (especially for objects).
- Can perform expressions in initialization list: a(i*2), b(i+j).
- MUST use initialization list for const members and reference members.

Key Points To Remember:
- Initialization vs assignment: initialization list initializes, body assigns.
- Order matters: Always initialized in declaration order in class.
- Writing b(j), a(i) doesn't change order - 'a' still initialized first.
- Use for const members, references, and base class constructors.
- More efficient: avoids creating temporary then assigning.
- Best practice: Match initialization list order with declaration order for clarity.
*/