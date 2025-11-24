#include<iostream>
#include<vector>        // Header file for vector container from STL
using namespace std;

// Function to display all elements of vector
void display(vector<int> &v){           // Passing vector by reference (to avoid copying)
    // vector<int> &v is the syntax for vector parameter
    for(int i=0; i<v.size(); i++){      // v.size() returns number of elements
        cout<<v[i]<<" ";                // Accessing elements using [] operator
    }
}

int main(){
    vector<int> vec1;       // Creating empty vector of integers
    // IMPORTANT: No need to specify size! Vector is dynamic
    // Vector automatically grows and shrinks as needed
    
    int size, element;
    cout<<"Enter the size of your vector: ";
    cin>>size;
    
    for(int i=0; i<size; i++){
        cout<<"Enter an element to add to the vector: ";
        cin>>element;
        vec1.push_back(element);        // push_back() adds element at the END of vector
        // Vector size increases automatically
    }
    
    vec1.pop_back();        // pop_back() removes the LAST element of vector
    // Vector size decreases by 1
    
    display(vec1);          // Displaying all remaining elements
    return 0;
}

/*
Concepts Learned:
1. Vector is a dynamic array from C++ STL (Standard Template Library)
2. No need to specify size - it grows/shrinks automatically
3. push_back() adds element at the end of vector
4. pop_back() removes last element from vector
5. size() function returns current number of elements
6. Vectors are safer than arrays - no overflow issues
7. Include <vector> header to use vectors

Key Points To Remember:
1. Vector syntax: vector<datatype> name;
2. push_back(element) adds at end, increases size by 1
3. pop_back() removes from end, decreases size by 1
4. Access elements using v[i] or v.at(i)
5. Pass vector by reference (&) to avoid copying entire vector
6. size() gives current number of elements (not capacity)
7. Vectors handle memory management automatically
*/