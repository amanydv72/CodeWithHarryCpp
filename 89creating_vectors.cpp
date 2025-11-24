#include<iostream>
#include<vector>        // For vector container
using namespace std;

static int j=1;         // Global counter to number the displays

// Template function to display any type of vector
template <class T>
void display(vector<T> &v){           // Generic vector parameter (works with int, char, etc.)
    cout<<"Displaying the vec"<<j<<": ";
    for(int i=0; i<v.size(); i++){
        // cout<<v[i]<<" ";          // Method 1
        cout<<v.at(i)<<" ";           // Method 2: Using at() function
    }
    cout<<endl;
    j++;                              // Incrementing counter for next display
}

int main(){
    // METHOD 1: Creating empty vector (zero length)
    vector<int> vec1;           // Zero length integer vector
    display(vec1);              // Displays nothing (empty vector)
    
    // METHOD 2: Creating vector with specific size
    vector<char> vec2(4);       // Creates 4-element char vector (all initialized to '\0')
    display(vec2);              // Displays 4 empty/null characters
    
    vec2.push_back('X');        // Adding 'X' at the end (size becomes 5)
    
    // METHOD 3: Creating vector by copying another vector
    vector<char> vec3(vec2);    // Creates copy of vec2 (has same 5 elements)
    display(vec3);              // Displays same as vec2
    
    // METHOD 4: Creating vector with size and default value
    vector<int> vec4(6, 4);     // Creates vector with 6 elements, all initialized to 4
    // Syntax: vector<type> name(size, value)
    display(vec4);              // Displays: 4 4 4 4 4 4
    
    cout<<vec4.size();          // Displays the size: 6
    
    return 0;
}

/*
Concepts Learned:
1. Four ways to create vectors: empty, with size, copy from another, with size and value
2. vector<type> name - creates empty vector
3. vector<type> name(size) - creates vector with specified size (default initialized)
4. vector<type> name(otherVector) - creates copy of another vector
5. vector<type> name(size, value) - creates vector with size and all elements = value
6. Template functions can work with vectors of any type

Key Points To Remember:
1. Empty vector: vector<int> v - size is 0
2. Sized vector: vector<int> v(5) - size is 5, elements are 0
3. Copy vector: vector<int> v2(v1) - v2 is copy of v1
4. Filled vector: vector<int> v(6, 4) - 6 elements, all are 4
5. size() returns current number of elements
6. push_back() adds element at end (increases size)
7. Can create vectors of any type: int, char, float, string, etc.
*/