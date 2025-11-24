// Virtual base class - solves diamond problem in multiple inheritance
#include<iostream>
using namespace std;

// Base class (top of diamond)
class student{
    protected:
        int roll_number;
    public:
        void set_roll_number(int r){
            roll_number = r;
        }
        void get_roll_number(){
            cout<<"The student's roll number is: "<<roll_number<<endl;
        }
};

// First derived class - uses VIRTUAL inheritance
class test: virtual public student{     // 'virtual public' or 'public virtual' both are same
    protected:
        float maths;
        float physics;
    public:
        void set_marks(int m1, int m2){
            maths = m1;
            physics = m2;
        }
        void get_marks(){
            cout<<"Marks obatined:"<<endl
                <<"Maths = "<<maths<<endl
                <<"Physics = "<<physics<<endl;
        }
};

// Second derived class - also uses VIRTUAL inheritance
class sports: virtual public student{
    protected:
        float score;
    public:
        void set_score(int sc){
            score = sc;
        }
        void get_score(){
            cout<<"The student's score is: "<<score<<endl;
        }
};

// Bottom class inheriting from both test and sports
// Without virtual inheritance, would have TWO copies of student (diamond problem)
// With virtual inheritance, only ONE copy of student exists
class result: public test, public sports{
    protected:
        float total;
    public:
        void display(){
            total = maths + physics + score;
            get_roll_number();      // No ambiguity - only one roll_number exists
            get_marks();
            get_score();
            cout<<"The student's total score is: "<<total<<endl;
        }
};

int main(){
    result r;
    r.set_roll_number(36);      // Sets the single roll_number
    r.set_marks(78, 86);
    r.set_score(92);
    r.display();
    return 0;
}

/*
Concepts Learned:
- Diamond problem: Multiple inheritance path to same base class creates duplicate copies.
- Virtual base class: Ensures only ONE copy of base class in derived class.
- Syntax: class Derived : virtual public Base { };
- Without virtual: result would have two roll_number (one from test, one from sports).
- With virtual: result has only one roll_number (shared by test and sports).

Key Points To Remember:
- Diamond structure: student → test, student → sports, test+sports → result.
- Virtual keyword prevents duplicate copies of base class.
- Use when multiple paths lead to same base class.
- Syntax: 'virtual public' or 'public virtual' (both valid).
- Solves ambiguity - no need for scope resolution.
- Essential for complex inheritance hierarchies.
*/