#include<iostream>
#include<map>           // For map container from STL
using namespace std;

int main(){
    // MAP: Associative array (stores key-value pairs)
    // Each key is unique and maps to exactly one value
    map<string,int> mapMArks;       // string is key type, int is value type
    // Syntax: map<keyType, valueType> name
    
    // Adding elements using [] operator
    mapMArks["Bhumi"] = 23;         // Key: "Bhumi", Value: 23
    mapMArks["Swami"] = 24;         // Key: "Swami", Value: 24
    mapMArks["Nami"] = 53;          // Key: "Nami", Value: 53
    mapMArks["Kami"] = 99;          // Key: "Kami", Value: 99

    // Adding multiple elements using insert() function
    mapMArks.insert({{"King Crimson", 999}, {"Piccolo", 34}});
    // Syntax: insert({{key1, value1}, {key2, value2}})

    // Iterating through map using iterator
    map<string,int> :: iterator iter;
    for(iter = mapMArks.begin(); iter != mapMArks.end(); iter++){
        // iter points to a pair (key-value pair)
        cout<<(*iter).first<<": "<<(*iter).second<<endl;
        // (*iter).first gives the KEY
        // (*iter).second gives the VALUE
        // Map automatically sorts elements by key (alphabetically for strings)
    }

    cout<<"The size of the map is: "<<mapMArks.size()<<endl;
    // size() returns number of key-value pairs (here: 6)
    
    cout<<"The max size of the map is: "<<mapMArks.max_size()<<endl;
    // max_size() returns maximum possible size map can hold
    
    cout<<"The empty's return value is: "<<mapMArks.empty()<<endl;
    // empty() returns 0 (false) if map has elements, non-zero (true) if empty
    // Here returns 0 because map has 6 elements
    
    return 0;
}

/*
Concepts Learned:
1. Map is an associative container that stores key-value pairs
2. Each key in map is unique
3. Map automatically sorts elements by key
4. Syntax: map<keyType, valueType> name
5. Access/insert using mapName[key] = value
6. Iterator's .first gives key, .second gives value
7. insert() can add multiple pairs at once

Key Points To Remember:
1. Map stores unique keys with associated values
2. Elements are automatically sorted by key
3. mapName[key] = value to add/modify element
4. Use (*iter).first for key, (*iter).second for value
5. size() gives number of pairs, empty() checks if map is empty
6. Maps are perfect for dictionary-like data (name->marks, id->data)
7. Searching by key is very fast (logarithmic time)
*/