#include<iostream>
#include<list>          // For list container
using namespace std;

// Function to display list elements
void display(list<int> &l1){
    list<int> :: iterator it;           // Iterator for traversal
    for(it=l1.begin(); it!=l1.end(); it++){
        cout<<*it<<" ";                 // Printing each element
    }
    cout<<endl;
}

int main(){
    list<int> list1;            // Creating empty list

    // Adding elements to list1 (unsorted order)
    list1.push_back(8);         // List1: 8
    list1.push_back(3);         // List1: 8 3
    list1.push_back(9);         // List1: 8 3 9
    list1.push_back(7);         // List1: 8 3 9 7
    display(list1);             // Displays: 8 3 9 7

    list1.reverse();            // Reversing the order of elements
    display(list1);             // Displays: 7 9 3 8 (reversed)

    // Creating and initializing list2
    list<int> list2(4);         // Creating list with 4 elements (all 0)
    list<int>:: iterator iter2;
    iter2 = list2.begin();
    *iter2 = 10;                // Setting values using iterator
    iter2++;
    *iter2 = 12;
    iter2++;
    *iter2 = 34;
    iter2++;
    *iter2 = 11;
    display(list2);             // Displays: 10 12 34 11

    list1.sort();               // Sorting list1 in ascending order
    list2.sort();               // Sorting list2 in ascending order
    display(list1);             // Displays: 3 7 8 9 (sorted)
    display(list2);             // Displays: 10 11 12 34 (sorted)

    list1.merge(list2);         // Merging list2 into list1
    // IMPORTANT: Both lists MUST be sorted before merging
    // After merge: list1 contains all elements in sorted order
    //              list2 becomes empty
    display(list1);             // Displays: 3 7 8 9 10 11 12 34 (merged and sorted)
    display(list2);             // Displays nothing (list2 is now empty)

    return 0;
}

/*
Concepts Learned:
1. reverse() reverses the order of list elements
2. sort() sorts list elements in ascending order
3. merge() combines two SORTED lists into one sorted list
4. After merge, source list becomes empty
5. merge() requires both lists to be sorted beforehand
6. All operations modify the list in-place

Key Points To Remember:
1. reverse() changes order: [1,2,3] becomes [3,2,1]
2. sort() arranges in ascending order by default
3. merge() works only on sorted lists
4. After list1.merge(list2): list1 has all elements, list2 is empty
5. merge() maintains sorted order
6. These are member functions of list class
7. Very efficient operations for lists (O(n) complexity)
*/