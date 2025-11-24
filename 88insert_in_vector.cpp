#include<iostream>
#include<vector>        // For vector container
using namespace std;

// Function to display all elements of vector
void display(vector<int> &v){           // Passing vector by reference
    for(int i=0; i<v.size(); i++){
        // cout<<v[i]<<" ";             // Method 1: Using [] operator
        cout<<v.at(i)<<" ";             // Method 2: Using at() function (both are same)
        // at() is safer - throws exception if index is out of bounds
    }
    cout<<endl;                         // Adding newline after displaying all elements
}

int main(){
    vector<int> vec1;       // Creating empty vector
    int size, element;
    cout<<"Enter the size of your vector: ";
    cin>>size;
    
    for(int i=0; i<size; i++){
        cout<<"Enter an element to add to the vector: ";
        cin>>element;
        vec1.push_back(element);        // Adding elements to vector
    }

    // ITERATOR: Special pointer used to point to vector elements
    vector<int> :: iterator i = vec1.begin();       // Defining iterator i
    // Syntax: vector<datatype> :: iterator iteratorName
    // vec1.begin() returns iterator pointing to FIRST element of vector
    
    display(vec1);                      // Displaying original vector
    
    vec1.insert(i, 566);        // insert(position, value)
    // Inserts 566 at position pointed by iterator i (first position)
    // All other elements shift right
    display(vec1);              // Vector now: 566, original elements...
    
    vec1.insert(i, 5, 88);      // insert(position, count, value)
    // Inserts value 88 FIVE times starting from position i
    // Syntax: insert(iterator, count, value)
    display(vec1);              // Vector now: 88,88,88,88,88,566, original elements...

    // // NOTE: This line causes issues because iterator position changes after insertion
    // vec1.insert(i+4, 66);    // Trying to insert at i+4 position
    // // Iterator 'i' still points to old position, but vector has changed
    // display(vec1);
    
    return 0;
}

/*
Concepts Learned:
1. Iterators are special pointers used to access container elements
2. begin() returns iterator pointing to first element
3. insert() function can insert elements at any position
4. insert(iterator, value) inserts one element
5. insert(iterator, count, value) inserts value multiple times
6. at(i) is safer than v[i] as it checks bounds
7. Iterator position may become invalid after insertions

Key Points To Remember:
1. Iterator syntax: vector<type> :: iterator name
2. begin() points to first element, end() points to position after last element
3. insert() shifts all elements to right to make space
4. insert(i, 5, 88) means insert 88 five times at position i
5. at() throws exception for invalid index, [] doesn't
6. After insertion, update iterator position if needed
7. Iterators are powerful but must be used carefully
*/