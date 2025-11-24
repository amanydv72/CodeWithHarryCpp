#include<iostream>
using namespace std;
// TEMPLATES: Allow writing generic code that works with any data type
// Without templates, we'd need separate classes for int, float, double, etc.
template <class T>          // Declaring template with parameter T (T can be any data type)
// T is like a placeholder - it will be replaced with actual type when object is created
class vector{
    public:
        T *arr;             // Pointer of type T (can be int*, float*, double*, etc.)
        int size;           // Size of the vector
        
        vector(int m){      // Constructor taking size as parameter
            size = m;
            arr = new T[size];      // Dynamically allocating array of type T
            // new creates array on heap memory
        }
        
        T dotProduct(vector &v){    // Function to calculate dot product
            // Returns type T (same as array type)
            T d=0;          // Initializing result variable of type T
            for(int i=0; i<size; i++){
                d += this->arr[i] * v.arr[i];
                // this->arr refers to calling object's array (e.g., v1.arr)
                // v.arr refers to passed object's array (e.g., v2.arr)
                // Multiplying corresponding elements and adding to sum
            }
            return d;       // Returning the dot product
        }
};

int main(){
    vector <int>v1(3);      // Creating vector object with int type (T = int)
    // Template parameter <int> tells compiler to replace T with int
    v1.arr[0]=3;            // Setting first element
    v1.arr[1]=2;            // Setting second element
    v1.arr[2]=4;            // Setting third element
    
    vector <int>v2(3);      // Creating second vector with int type
    v2.arr[0]=5;
    v2.arr[1]=2;
    v2.arr[2]=1;
    
    int a = v1.dotProduct(v2);        // v1 calls function, v2 is passed as argument
    // Calculation: 3*5 + 2*2 + 4*1 = 15 + 4 + 4 = 23
    cout<<a<<endl;          // Printing integer dot product

    vector <float>v3(3);      // Creating vector object with float type (T = float)
    // Same class, different data type - that's the power of templates!
    v3.arr[0]=3.2;
    v3.arr[1]=2.3;
    v3.arr[2]=4.1;
    
    vector <float>v4(3);      // Creating second float vector
    v4.arr[0]=5.2;
    v4.arr[1]=2.3;
    v4.arr[2]=1.4;
    
    float b = v3.dotProduct(v4);        // v3 calls function, v4 is passed
    // Calculation: 3.2*5.2 + 2.3*2.3 + 4.1*1.4 (float multiplication)
    cout<<b<<endl;          // Printing float dot product
    return 0;
}

/*
Concepts Learned:
1. Templates allow creating generic classes that work with any data type
2. Syntax: template <class T> before class declaration
3. T is a placeholder that gets replaced with actual type at compile time
4. Same class can be used for int, float, double, char, etc.
5. Specify type in angular brackets when creating object: vector<int>, vector<float>
6. All occurrences of T in class are replaced with specified type

Key Points To Remember:
1. Templates eliminate need to write separate classes for each data type
2. Type is specified during object creation using angular brackets <>
3. T can be used as return type, parameter type, or variable type
4. Template makes code reusable and type-safe
5. Compiler generates separate code for each type used
6. this pointer refers to calling object, passed reference refers to argument object
*/