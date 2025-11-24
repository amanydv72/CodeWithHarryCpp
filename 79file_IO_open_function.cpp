#include<iostream>      // For cout
#include<fstream>       // For file handling classes
using namespace std;
int main(){
    ofstream out;       // Creating ofstream object without opening file yet
    out.open("77sample1.txt");       // Opening file using open() member function
    // ALTERNATIVE METHOD: ofstream out("77sample1.txt"); would do both in one step
    // open() is inherited from base class fstreambase
    // Two ways to open file: 1) Using constructor while declaring object
    //                        2) Using open() member function after declaring object

    // File is now open for writing
    out<<"Sore ga Niiiceeeee\n";            // Writing first line to file
    out<<"Hmmmmmm\n";                       // Writing second line to file
    out<<"Nani wo surunda, Kakyoinnnnnn!!!";// Writing third line to file
    out.close();        // Closing file using close() member function
    // Important: Always close file to save changes and free resources

    ifstream in;        // Creating ifstream object without opening file yet
    in.open("77sample1.txt");       // Opening same file in reading mode
    // ALTERNATIVE METHOD: ifstream in("77sample1.txt"); would do both in one step
    
    string s1, s2, s3;      // Creating three strings to store data
    in>>s1>>s2>>s3;     // Reading first three words from file (stops at whitespace)
    // operator>> reads word by word, ignoring spaces and newlines
    cout<<s1<<endl;     // Printing first word
    cout<<s2<<endl;     // Printing second word
    cout<<s3<<endl;     // Printing third word
    
    getline(in, s1);    // Reading remaining part of current line (may be empty)
    getline(in, s2);    // Reading next complete line
    getline(in, s3);    // Reading next line (empty if no more lines exist)
    
    cout<<s1<<endl;     // Printing remaining part/linebreak from first line
    cout<<s2<<endl;     // Printing second line
    cout<<s3<<endl;     // Printing third line or empty if file ended
    
    in.close();        // Closing file using close() member function
    return 0;
}

/*
Concepts Learned:
1. open() member function provides alternative way to open files
2. File can be opened in two ways: constructor method or open() method
3. Reading with >> operator reads word by word (stops at whitespace)
4. getline() reads line by line (reads until newline character)
5. File pointer moves forward automatically with each read operation
6. Same file can be written to and then read from in same program

Key Points To Remember:
1. open() function syntax: objectName.open("filename.txt")
2. Always close files after operations to prevent data loss
3. Use >> for word-by-word reading, use getline() for line-by-line reading
4. Reading operations continue from where previous operation left off
5. getline() can read empty lines or linebreaks
6. ofstream opens in write mode, ifstream opens in read mode
*/