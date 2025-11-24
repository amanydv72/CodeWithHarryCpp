#include<iostream>
#include<list>          // For list container from STL
using namespace std;

// Function to display all elements of list
void display(list<int> &l1){
    list<int> :: iterator it;           // Creating iterator for list
    for(it=l1.begin(); it!=l1.end(); it++){     // Loop from begin to end
        cout<<*it<<" ";                 // *it gives value at iterator position
        // * is dereferencing operator (like pointers)
    }
    cout<<endl;
}

int main(){
    // LIST: Doubly linked list container from STL
    // Unlike vector, list allows fast insertion/deletion at both ends
    list<int> list1;            // Creating empty list (zero length)

    // Adding elements at the end using push_back
    list1.push_back(4);         // List: 4
    list1.push_back(5);         // List: 4 5
    list1.push_back(6);         // List: 4 5 6
    list1.push_back(7);         // List: 4 5 6 7

    list<int> :: iterator iter;     // Creating iterator to traverse list
    iter = list1.begin();           // Pointing iterator to first element

    cout<<*iter<<" ";         // Prints 4 (first element)
    iter++;                   // Moving to second position

    cout<<*iter<<" ";         // Prints 5 (second element)
    iter++;                   // Moving to third position

    cout<<*iter<<" ";         // Prints 6 (third element)
    iter++;                   // Moving to fourth position

    cout<<*iter<<" ";         // Prints 7 (fourth element)
    iter++;                   // Moving beyond last element

    // IMPORTANT: In this implementation, iterator wraps around
    // After last element, iter goes back to first element (circular behavior)
    cout<<*iter<<" ";         // Prints 4 again (wraps to first element)
    // NOTE: Standard list doesn't wrap - this is implementation specific

    cout<<endl;
    display(list1);           // Displaying entire list: 4 5 6 7

    // ANOTHER WAY TO CREATE A LIST
    list<int> list2(4);         // Creating list with 4 elements (all initialized to 0)
    // IMPORTANT: list2(4) creates list with four 0s
    // Don't use push_back here - use iterators to modify existing elements

    // Inserting elements using iterators (modifying existing elements)
    list<int>:: iterator iter2;
    iter2 = list2.begin();      // Point to first element
    *iter2 = 24;                // Set first element to 24
    iter2++;                    // Move to second
    *iter2 = 25;                // Set second element to 25
    iter2++;                    // Move to third
    *iter2 = 26;                // Set third element to 26
    iter2++;                    // Move to fourth
    *iter2 = 27;                // Set fourth element to 27
    display(list2);             // Displays: 24 25 26 27

    return 0;
}

/*
Concepts Learned:
1. List is a doubly linked list container from STL
2. Lists allow efficient insertion/deletion at both ends
3. Iterators are used to traverse and access list elements
4. *iterator gives the value, iterator++ moves to next element
5. list<type> name(size) creates list with size elements (all 0)
6. push_back() adds at end, can also use push_front() for beginning
7. Must use * to dereference iterator to get/set value

Key Points To Remember:
1. List syntax: list<type> name;
2. Iterator syntax: list<type> :: iterator name
3. begin() points to first element, end() points past last element
4. Use *iter to access value, iter++ to move forward
5. list(4) creates 4 zeros, not empty list
6. Cannot use [] operator with lists (unlike vectors)
7. Lists are better than vectors for frequent insertions/deletions
*/