// Demonstrates pointer arithmetic - performing math operations on pointers
#include<iostream>
using namespace std;

int main(){
    int scienceMarks[] = {44, 45, 46 , 48};
    int *ptr = scienceMarks;        // Array name is the address of first element
    
    cout<<"The science marks are:"<<endl;
    cout<<*(ptr)<<endl;      // Points to scienceMarks[0]
    cout<<*(ptr+1)<<endl;    // Points to scienceMarks[1]
    cout<<*(ptr+2)<<endl;    // Points to scienceMarks[2]
    cout<<*(ptr+3)<<endl;    // Points to scienceMarks[3]
    
    // If ptr points to first element of an array, ptr+1 points to second, and so on
    // Note: If ptr stores address 32 and is an int pointer, ptr+1 = 32+4 = 36
    // Because sizeof(int) = 4 bytes
    
    // Pointer arithmetic formula: address(new) = address(current) + (i * sizeof(datatype))
    return 0;
}

/*
Concepts Learned:
- Pointer arithmetic allows moving through array elements using pointers.
- ptr+i moves pointer by i elements (not i bytes).
- The array name alone represents the address of the first element.
- Incrementing a pointer moves it to the next element based on data type size.

Key Points To Remember:
- ptr+1 doesn't add 1 byte, it adds sizeof(datatype) bytes.
- For int (4 bytes): ptr+1 adds 4, ptr+2 adds 8, etc.
- *(ptr+i) is equivalent to arr[i].
- Pointer arithmetic only works with arrays or dynamically allocated memory.
*/