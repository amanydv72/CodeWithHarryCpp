// Multilevel inheritance example - student → exam → result chain
#include<iostream>
using namespace std;

// Level 1: Base class
class student{
    private:
        int roll_number;		// Private data
    public:
        void set_roll_number(int);
        int get_roll_number();
};

void student :: set_roll_number(int n){
    roll_number = n;
}

int student :: get_roll_number(){
    cout<<"The roll number of the student is "<<roll_number<<endl;
}

// Level 2: Derived from student
class exam : public student{
    protected:
        float maths;
        float science;
    public:
        void set_marks(float, float);
        void get_marks();
};

void exam :: set_marks(float m1, float m2){
    maths = m1;
    science = m2;
}

void exam :: get_marks(){
    cout<<"Marks obtained in maths: "<<maths<<endl;
    cout<<"Marks obtained in science: "<<science<<endl;
}

// Level 3: Derived from exam (which is derived from student)
class result : public exam{
    float percentage;
    public:
        void display_result(){
            get_roll_number();		// From student class (2 levels up)
            get_marks();			// From exam class (1 level up)
            percentage = (maths+science)/2;		// Can access protected members from exam
            cout<<"The percentage obtained is "<<percentage<<endl;
        }
};

int main(){
    result r;
    // 'r' has access to members from all three levels
    r.set_roll_number(36);		// From student class
    r.set_marks(98, 97);		// From exam class
    r.display_result();			// From result class
    return 0;
}

/*
Concepts Learned:
- Multilevel inheritance: Class inherits from another derived class.
- Forms chain: student → exam → result.
- result class can access members from both student and exam classes.
- Each level adds more specific functionality.
- Protected members (maths, science) accessible in derived classes.
- Represents real-world hierarchy: student takes exam, receives result.

Key Points To Remember:
- Multilevel: A → B → C (linear chain of inheritance).
- Each derived class inherits from previous level.
- Bottom-most class (result) has cumulative access to all levels.
- Use protected for data shared across inheritance chain.
- student provides basic info, exam adds marks, result calculates percentage.
- Clean separation of concerns at each level.
*/