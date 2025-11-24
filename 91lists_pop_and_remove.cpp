#include<iostream>
#include<list>          // For list container
using namespace std;

// Function to display list elements
void display(list<int> &l1){
    list<int> :: iterator it;           // Creating iterator
    for(it=l1.begin(); it!=l1.end(); it++){     // Traversing from begin to end
        cout<<*it<<" ";                 // Printing value at iterator position
    }
    cout<<endl;
}

int main(){
    list<int> list1;            // Creating empty list

    // Adding elements to the end
    list1.push_back(4);         // List: 4
    list1.push_back(5);         // List: 4 5
    list1.push_back(6);         // List: 4 5 6
    list1.push_back(7);         // List: 4 5 6 7
    list1.push_back(8);         // List: 4 5 6 7 8
    display(list1);             // Displays: 4 5 6 7 8
    
    list1.pop_back();           // Removes LAST element (8)
    display(list1);             // Displays: 4 5 6 7
    
    list1.pop_front();          // Removes FIRST element (4)
    // pop_front() is specific to list (not available in vector)
    display(list1);             // Displays: 5 6 7
    
    list1.remove(6);            // Removes ALL occurrences of value 6
    // If there are multiple 6s in list, all will be removed
    display(list1);             // Displays: 5 7
    
    return 0;
}

/*
Concepts Learned:
1. pop_back() removes last element from list
2. pop_front() removes first element from list (list-specific)
3. remove(value) removes ALL occurrences of specified value
4. Lists support operations at both front and back efficiently
5. Removal operations automatically adjust list size
6. remove() searches entire list and removes all matches

Key Points To Remember:
1. pop_back() removes from end, pop_front() removes from front
2. pop_front() is NOT available in vectors (only in lists)
3. remove(value) removes by VALUE, not by position
4. remove() removes ALL occurrences, not just first one
5. These operations decrease list size automatically
6. Lists are doubly-linked, so front/back operations are O(1)
7. remove() scans entire list to find all matching elements
*/