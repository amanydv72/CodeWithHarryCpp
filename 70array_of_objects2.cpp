// Array of objects with user input - practical example
#include<iostream>
using namespace std;

class item{
    int id;
    float price;
    public:
        void set_data(){
            cout<<"Enter id and price:\n";
            cin>>id>>price;
        }
        void get_data(){
            cout<<"The id is "<<id<<endl;
            cout<<"The price is "<<price<<endl;
        }
};

int main(){
    // Dynamically allocate array of 3 item objects
    item *ptr = new item[3];
    
    // Input data for all items
    for(int i=0; i<3; i++){
        cout<<"For item no. "<<i+1<<endl;
        (ptr+i)->set_data();        // Pointer arithmetic to access i-th object
    }
    
    // Display data for all items
    for(int i=0; i<3; i++){
        cout<<"For item no. "<<i+1<<endl;
        (ptr+i)->get_data();        // All three syntaxes below are equivalent:
        //(*(ptr+i)).get_data();    // Dereference then use dot operator
        //ptr[i].get_data();        // Array notation
    }
    return 0;
}

/*
Three equivalent ways to access object members through pointer:

1. ptr->function();             // With arrow operator (without dereference)
   Example: ptr->set_data(); or (ptr+1)->set_data();

2. (*ptr).function();           // With dereference operator then dot operator
   Example: (*ptr).set_data(); or (*(ptr+1)).set_data();

3. ptr[i].function();           // Using array notation then dot operator
   Example: ptr[i].set_data() or ptr[i+1].set_data()
*/

/*
Concepts Learned:
- Array of objects with dynamic allocation for flexible size.
- Three equivalent syntaxes for accessing object members via pointer.
- Pointer arithmetic: (ptr+i) moves to i-th element.
- Practical use: Storing multiple items with user input.
- Loops make it easy to process multiple objects.

Key Points To Remember:
- ptr[i] == *(ptr+i) (array notation is syntactic sugar)
- (ptr+i)->func() == (*(ptr+i)).func() == ptr[i].func()
- Arrow (->) used with pointers, dot (.) used with objects
- For loops simplify working with arrays of objects
- Dynamic allocation allows runtime size determination
*/