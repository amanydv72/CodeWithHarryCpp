#include<iostream>      // For cout, cin
#include<fstream>       // For file handling classes
using namespace std;
int main(){
    // ofstream to write in a file
    ofstream out("77sample1.txt");     // Creating ofstream object and opening file in write mode

    string stando;          // Creating empty string to store user input
    cout<<"Enter your stand name: ";
    cin>>stando;         // Reading input from user (only first word before space/enter)

    out<<"Ore no stando no namae wa "+stando;        // Writing concatenated string into file
    // The << operator writes data to file just like cout writes to console
    // IMPORTANT: Only writes "Ore no stando no namae wa " + first word from stando
    out.close();        // Closing file connection using close() member function
    // Always close files after operations to save changes and free resources

    // ifstream to read from a file
    ifstream in("77sample1.txt");       // Creating ifstream object and opening same file in read mode

    string st;          // Creating empty string to store data read from file
    // in>>st;          // This would only read first word (commented out)
    getline(in, st);    // Reading entire line from file into string st
    cout<<st;           // Displaying the complete line that was written to file earlier
    in.close();         // Closing file connection using close() member function
    return 0;
}

/*
Concepts Learned:
1. Same program can both write to and read from a file sequentially
2. File must be closed after writing before reading to ensure data is saved
3. ofstream is used for writing, ifstream is used for reading
4. close() function must be called to properly close file connections
5. cin>> reads only one word, getline() reads entire line with spaces

Key Points To Remember:
1. Always close files after operations using close() function
2. Writing and reading can happen in same program but file must be closed between operations
3. File opened with ofstream will be in write mode
4. File opened with ifstream will be in read mode
5. Data written to file is saved permanently on disk
6. Use getline() to read complete sentences, use >> to read single words
*/