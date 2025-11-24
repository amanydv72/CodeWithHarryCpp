#include<iostream>      // For cout
#include<fstream>       // For file handling classes: ifstream, ofstream
/*
These are some useful classes for working with files in C++:
1.  fstreambase        --> Base class for file operations
2.  ifstream           --> Derived from fstreambase (input file stream - for reading)
3.  ofstream           --> Derived from fstreambase (output file stream - for writing)
*/

// In order to work with files in C++, you will have to open it. Primarily, there are 2 ways to open a file:
// 1.   Using the constructor        --> Opens file when creating object
// 2.   Using the member function open() of the class  --> Opens file after creating object

using namespace std;
int main(){
    // // Writing in a file using constructor of class ofstream (output stream)

    // string s1 = "ZAWARUDO no chikara";          // Creating a string s1 to write into file
    // ofstream output("77sample1.txt");           // Opening file "77sample1.txt" in writing mode
    // // ofstream is a class and output is an object we created
    // // Constructor of ofstream opens the file in writing mode automatically
    // output<<s1;      // Writing string s1 into the file using << operator (same as cout)


    // Reading from a file using constructor of class ifstream (input stream)
    
    ifstream input("77sample2.txt");              // Opening file "77sample2.txt" in reading mode
    // ifstream is a class and input is an object we created
    // Constructor of ifstream opens the file in reading mode automatically
    string s2;              // Creating empty string s2 to store data read from file
    input>>s2;              // Reading from file into string s2 using >> operator (same as cin)
    cout<<s2;               // Printing the contents of string s2
    // IMPORTANT: input>>s2 reads only ONE word (stops at space or newline)
    // So if file has "Hello World", only "Hello" will be stored in s2
    getline(input, s2);     // Reading the complete line from file into string s2
    // getline() reads the entire line including spaces until newline character
    // s2 now gets overwritten with the first line of the file
    cout<<s2<<endl;         // Printing the first line of the file
    getline(input, s2);     // Reading second line from file into string s2
    // s2 gets overwritten again with the second line
    cout<<s2;               // Printing the second line of the file
    return 0;
}

/*
Concepts Learned:
1. File handling in C++ uses classes from <fstream> header
2. ifstream class is used for reading from files (input file stream)
3. ofstream class is used for writing to files (output file stream)
4. Files can be opened using constructor: ifstream input("filename.txt")
5. operator>> reads one word at a time (stops at whitespace)
6. getline() function reads entire line including spaces until newline

Key Points To Remember:
1. ifstream opens file in read mode, ofstream opens file in write mode
2. Use >> operator to read single words, use getline() to read complete lines
3. File is automatically opened when object is created using constructor
4. Data read from file overwrites previous value of the variable
5. getline() takes two parameters: input stream object and string variable
6. Reading operations move file pointer forward automatically
*/