#include<iostream>      // For cout
#include<fstream>       // For file handling classes
using namespace std;
int main(){
    ofstream out;                   // Creating ofstream object for writing
    out.open("77sample1.txt");      // Opening file in write mode
    
    int i = 0;
    while(i<10){            // Loop runs 10 times
        out<<"muda\n";      // Writing "muda" followed by newline to file
        i++;                // Incrementing counter
    }
    out.close();            // Closing file after writing
    // File now contains 10 lines, each having word "muda"

    ifstream in;                    // Creating ifstream object for reading
    in.open("77sample1.txt");       // Opening same file in read mode
    
    string st;              // String to store each word read from file
    // eof() = "End Of File" function
    // eof() returns 0 (false) when NOT at end of file
    // eof() returns non-zero (true) when end of file is reached
    while(in.eof()==0){             // Loop continues until end of file is reached
        in>>st;                     // Reading next word from file into string st
        cout<<st<<endl;             // Printing the word and adding linebreak
        // We added endl to break line after printing each word
        // ALTERNATIVE: Can use getline(in, st) to read line by line instead of word by word
    }
    in.close();                     // Closing file after reading
    return 0;
}

// NOTE: getline() prints whitespaces too, until linebreak is encountered
// operator>> ignores whitespaces and reads only words

/*
Concepts Learned:
1. eof() function checks if end of file has been reached
2. eof() returns 0 when file has more data to read
3. eof() returns non-zero value when end of file is reached
4. while loop with eof() is useful for reading entire file
5. operator>> reads word by word, getline() reads line by line
6. Writing and reading from same file in one program is possible

Key Points To Remember:
1. Always check eof() to avoid reading beyond file end
2. Syntax: while(in.eof()==0) means "while NOT at end of file"
3. Close file after writing before reading to ensure data is saved
4. eof() is a member function of ifstream/ofstream classes
5. Use eof() in loop condition to read complete file dynamically
6. operator>> skips whitespaces, getline() includes them until newline
*/