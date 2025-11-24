// Demonstrates using arrays as member variables in classes
#include<iostream>
using namespace std;

class school{
    // Arrays can be members of a class, stored for multiple entries
    int roll[100], rank[100], counter;  // Private arrays to store data for up to 100 students
    
    public:
        void initCount(){
            counter=0;      // Initialize counter to track number of students
        }
        void setData();
        void dispData();
};

void school :: setData(){
    // Add data for one student and increment counter
    cout<<"Enter the roll number for student "<<counter+1<<": ";
    cin>>roll[counter];
    cout<<"Enter the rank for student "<<counter+1<<": ";
    cin>>rank[counter];
    counter++;      // Move to next position
}

void school :: dispData(){
    // Display all stored student data
    for(int i=0; i<counter; i++){
        cout<<"The rank for roll number "<<roll[i]<<" is: "<<rank[i]<<endl;
    }
}

int main(){
    school MyHero;
    MyHero.initCount();     // Initialize counter before use
    MyHero.setData();       // Add student 1
    MyHero.setData();       // Add student 2
    MyHero.setData();       // Add student 3
    MyHero.dispData();      // Display all students
    return 0;
}

/*
Concepts Learned:
- Arrays can be member variables of a class.
- Class can maintain multiple related data items internally.
- Counter variable tracks how many elements are in use.
- Encapsulation: arrays are private, accessed through public functions.

Key Points To Remember:
- Arrays in classes work like regular arrays.
- Need a counter or size variable to track used elements.
- Useful for storing collections of data in objects.
- Provides better organization than separate global arrays.
*/