// Nesting of classes - defining a class inside another class
#include<iostream>
#include<string>
using namespace std;

class Student{
    int rollNum;
    string name;
    
    // Nested class (inner class) - defined inside Student class
    class Address{
        int houseNo;
        string city;
        string district;
        int pinCode;
        public:
            void setAddress(int houseNum, string cityName, string districtName, int PinCode){
                houseNo = houseNum;
                city = cityName;
                district = districtName;
                pinCode = PinCode;
            }
            void displayAddress(){
                cout<<"House Number: "<<houseNo<<endl;
                cout<<"City Name: "<<city<<endl;
                cout<<"District Name: "<<district<<endl;
                cout<<"Pincode: "<<pinCode<<endl;
            }
            // void FromAddress(Student obj){
            //     obj.name = "Boom";           // (i) Nested class CAN access private members of enclosing class
            // }
    };
    
    // void FromStudent(Address obj){
    //     obj.city = "NotBoom";               // (ii) Enclosing class CANNOT access private members of nested class
    // }
    
    Address add;        // Object of nested class as member of enclosing class
    
    public:
        void setRoll(int num){
            rollNum = num;
        }
        void setName(string Name){
            name = Name;
        }
        void setAdd(int houseNum, string cityName, string districtName, int PinCode){
            add.setAddress(houseNum, cityName, districtName, PinCode);
        }
        void display(){
            cout<<"The boy's details are:"<<endl;
            cout<<"Roll Number: "<<rollNum<<endl;
            cout<<"Name: "<<name<<endl;
            add.displayAddress();       // Call nested class function
        }
};

int main(){
    // Address add;                 // INVALID: Cannot directly create object of private nested class
    // Student::Address add;        // VALID only if Address is public nested class

    Student st;
    st.setRoll(36);
    st.setName("JOJO");
    st.setAdd(24, "BodhGaya", "Gaya", 824231);
    st.display();

    // Enclosing class CANNOT access private members of nested class directly
    // But nested class CAN access private members of enclosing class

    return 0;
}

/*
According to IBM.com:
    Member functions of a nested class follow regular access rules,
    and have NO special access privileges to members of their enclosing classes.
    Member functions of the enclosing class have NO special access to members of a nested class.
*/

/*
However, in practice:
(i) Line with obj.name = "Boom" was valid even though 'name' is private member of Student
    and we accessed it from within nested class Address.
Hence, nested class CAN access private members of its enclosing class (implementation-dependent).

(ii) Line with obj.city = "NotBoom" was NOT valid because 'city' is private member of Address
    and we tried to access it from enclosing class Student.
Hence, enclosing class CANNOT access private members of its nested classes.

Note: Access rules may vary by compiler. Best practice: Follow standard access rules.
*/

/*
Concepts Learned:
- Nested class: Class defined inside another class.
- Syntax: class Outer { class Inner { }; };
- Nested class is scoped within enclosing class.
- Access to nested class depends on its access modifier (private/public).
- Enclosing class can have member objects of nested class type.
- Useful for grouping related classes (Student has Address).

Key Points To Remember:
- Private nested class: Only accessible within enclosing class.
- Public nested class: Accessible outside using Outer::Inner.
- Nested class does NOT automatically access enclosing class's private members (standard).
- Enclosing class does NOT access nested class's private members.
- Use nesting for logical grouping and encapsulation.
- Real example: Student and Address are closely related.
*/