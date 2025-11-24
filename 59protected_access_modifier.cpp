// Protected access modifier - accessible in derived classes but not outside
#include<iostream>
using namespace std;

class base{
	protected:
		int a=1;		// Protected member - accessible in derived classes
	private:
		int b=2;		// Private member - NOT accessible in derived classes
	public:
		int c=3;		// Public member - accessible everywhere
};

/*
Inheritance Visibility Table:
Member Type          	Public Derivation      	Private Derivation    	Protected Derivation
1. Private members    	Not Inherited           Not Inherited           Not Inherited              
2. Protected members   	Protected               Private                 Protected                    
3. Public members    	Public					Private         		Protected               
*/

class derived : public base{
	// Because of public derivation:
	// 'a' was protected → derived as protected member
	// 'b' was private → NOT derived (not accessible)
	// 'c' was public → derived as public member
	
	// Derived class CAN use protected members of base class
	// But main function CANNOT use protected members
	protected:
		void getdata1(){
			cout<<a<<endl;		// Can access 'a' (protected member)
		}
	public:
	void getdata2(){
		cout<<a<<endl;		// 'a' accessible - inherited as protected member
		
		// cout<<b<<endl;	// ERROR: 'b' not accessible - private member not inherited

		cout<<c<<endl;		// 'c' accessible - inherited as public member
	}
};

int main(){
	derived d;
	// d.getdata1();	// ERROR: Can't call - getdata1() is protected member
	d.getdata2();		// OK: getdata2() is public member
	// d.a would give ERROR - 'a' is protected, not accessible outside class
	return 0;
}

/*
Concepts Learned:
- Protected members are accessible in the class and its derived classes.
- Private members are never inherited - completely inaccessible in derived classes.
- Public members are accessible everywhere (inside, derived, outside).
- With public derivation: protected stays protected, public stays public.
- Main function cannot access protected or private members.

Key Points To Remember:
- Public: Accessible everywhere (class, derived class, outside).
- Protected: Accessible in class and derived classes only, NOT outside.
- Private: Only accessible within the same class (not even in derived classes).
- Use protected when you want inheritance but hide from outside world.
- Table shows how access changes with different derivation modes.
*/