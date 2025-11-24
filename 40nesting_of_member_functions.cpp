// Demonstrates nesting of member functions - calling one member function from another
#include<iostream>
#include<string>
using namespace std;

class binary{
    private:
        void check();       // Private function - only accessible within class
        
    public:
        string s;           // Public variable
        void getS();        // Public functions
        void rev();
        void display();
};

void binary :: getS(){
    cout<<"Enter a binary number: ";
    cin>>s;
    check();        // Call private function from within public function
    // This is nesting of member functions - one function calling another
    // Don't need to use object name here (already inside class)
    // Validates the binary number in the same function call
}

void binary :: check(){
    // Check if entered string contains only 0s and 1s
    for(int i=0; i<s.length(); i++){
        if(s.at(i)!='0' && s.at(i)!='1'){
            cout<<"Incorrect binary number entered.\n";
            exit(0);    // Exit program if invalid
        }
    }
    cout<<"Valid binary number entered.\n";
}

void binary :: rev(){
    // Calculate one's complement (flip all bits)
    for(int i=0; i<s.length(); i++){
        if(s.at(i)=='0'){
            s.at(i)='1';
        }
        else{
            s.at(i)='0';
        }
    }
}

void binary :: display(){
    cout<<"It's one's compliment is: ";
    // Can directly print the string instead of char by char
    cout<<s;
    cout<<endl;
}

int main(){
    binary num;     // binary is class name, num is object
    num.getS();     // Takes input and validates
    // num.check();     // ERROR: Private function is inaccessible from outside class
    num.rev();      // Calculates one's complement
    num.display();  // Displays result
    return 0;
}

/*
Concepts Learned:
- Nesting: a member function can call another member function of the same class.
- Private functions can be called by public functions within the class.
- Object name is not needed when calling member functions from within the class.
- Useful for helper functions that shouldn't be accessed directly from outside.

Key Points To Remember:
- Private functions provide internal functionality not exposed to users.
- Public functions can use private functions freely.
- This design pattern enhances encapsulation and security.
- Common pattern: public interface functions call private implementation functions.
*/