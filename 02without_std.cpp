// Demonstrates the use of "using namespace std" to avoid writing std:: every time
#include<iostream>
using namespace std;
// By using "namespace std", we don't have to write std::cin or std::cout every time
// This makes code shorter and easier to read

int main(){
    cout<<"Hello World";    // No need to write std::cout
    return 0;
}

/*
Concepts Learned:
- "using namespace std" brings all standard library names into the current scope.
- It saves typing std:: before every standard library function.
- Without this line, you must use std::cout, std::cin, etc.

Key Points To Remember:
- Using namespace std is convenient for small programs.
- In large projects, it's better to use std:: to avoid name conflicts.
- Namespaces help organize code and prevent naming collisions.
*/