#include<iostream>
#include<functional>        // For function objects like greater<>
#include<algorithm>         // For sort() function
using namespace std;

int main(){
    // FUNCTION OBJECTS (FUNCTORS): Functions wrapped in a class to behave like objects
    // They can be passed as parameters to other functions
    // Used heavily in STL algorithms like sort, find, etc.
    
    int arr[] = {93, 2, 34, 55, 42, 12, 19, 13, 24, 32};
    // Array with 10 elements
    
    sort(arr, arr+5);       // Sorting first 5 elements in ASCENDING order
    // Syntax: sort(start_pointer, end_pointer)
    // arr = pointer to first element
    // arr+5 = pointer to 6th element (sorts elements 0 to 4)
    // Default sorting is ascending (smallest to largest)
    
    sort(arr, arr+10, greater<int>());      // Sorting all 10 elements in DESCENDING order
    // Syntax: sort(start, end, comparator)
    // greater<int>() is a FUNCTOR (function object)
    // It's a class that overloads () operator to act like a function
    // greater<int>() sorts in decreasing order (largest to smallest)
    
    // Displaying all elements after sorting
    for(int i=0; i<10; i++){
        cout<<arr[i]<<endl;
    }
    // Output: First 5 will be in descending order, rest also in descending
    
    return 0;
}

/*
Concepts Learned:
1. Function objects (functors) are classes that can be called like functions
2. sort() function sorts array elements
3. sort(start, end) sorts in ascending order by default
4. sort(start, end, greater<type>()) sorts in descending order
5. greater<int>() is a built-in functor from <functional> header
6. Pointers arithmetic: arr+5 points to 6th element
7. Functors make algorithms more flexible and reusable

Key Points To Remember:
1. sort() needs <algorithm> header
2. greater<type>() needs <functional> header
3. sort(arr, arr+n) sorts first n elements
4. greater<int>() is a functor for descending order
5. less<int>() would be for ascending order (but it's default)
6. Functors are objects that behave like functions using () operator
7. STL provides many built-in functors: greater, less, plus, minus, etc.
*/