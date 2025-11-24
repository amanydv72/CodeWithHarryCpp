#include<iostream>
#include<string>        // For string class
using namespace std;

class Binary{
    private:
        string s;           // Private member to store binary string
    public:
        void getBinary(){
            cout<<"Enter the binary number: ";
            cin>>s;         // Getting binary number from user as string
            checkBinary();  // Calling checkBinary to validate input
        };
        void checkBinary();         // Declaration of validation function
        void onesComplement();      // Declaration of complement function
};

// Function to check if entered number is valid binary
void Binary :: checkBinary(){
    for(int i=0; i<s.length(); i++){        // Looping through each character
        if(s.at(i)!='0' && s.at(i)!='1'){   // Checking if character is NOT 0 or 1
            cout<<"Invalid binary number.";  // Error message
            exit(0);                        // Terminating program if invalid
        }
    }
    // If loop completes, binary is valid
}

// Function to calculate one's complement of binary number
void Binary :: onesComplement(){
    for(int i=0; i<s.length(); i++){        // Looping through each digit
        if(s.at(i)=='0'){                   // If digit is 0
            s.at(i)='1';                    // Change it to 1
        }
        else{                               // If digit is 1
            s.at(i)='0';                    // Change it to 0
        }
    }
    // One's complement: flip all bits (0 becomes 1, 1 becomes 0)
    cout<<s;                                // Displaying the complement
}

int main(){
    Binary b;           // Creating object of Binary class
    b.getBinary();      // Getting binary input from user and validating it
    // b.checkBinary(); // Already called inside getBinary(), no need to call again
    b.onesComplement(); // Calculating and displaying one's complement
    return 0;
}

/*
Concepts Learned:
1. String class can be used to store and manipulate binary numbers
2. s.at(i) accesses character at index i of string
3. exit(0) terminates the program immediately
4. Nesting of member functions: one function calling another
5. One's complement means flipping all bits (0→1, 1→0)
6. Input validation is important before processing data
7. Private members ensure data encapsulation

Key Points To Remember:
1. s.at(i) can both read and modify character at position i
2. s.length() returns number of characters in string
3. exit(0) stops program execution (used for error handling)
4. One's complement flips all bits of binary number
5. Member functions can call other member functions of same class
6. Validation should happen before data processing
7. This is a practical example of class-based program design
*/