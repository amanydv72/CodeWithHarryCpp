#include<iostream>
#define MAX_SIZE 100        // Maximum size of stack
using namespace std;

// Stack implementation using Array
// LIFO - Last In First Out principle
class StackArray{
    private:
        int arr[MAX_SIZE];  // Array to store stack elements
        int top;            // Index of top element (-1 means empty)
        
    public:
        // Constructor
        StackArray(){
            top = -1;       // Initially stack is empty
        }
        
        // Check if stack is empty
        // Time Complexity: O(1)
        bool isEmpty(){
            return (top == -1);
        }
        
        // Check if stack is full
        // Time Complexity: O(1)
        bool isFull(){
            return (top == MAX_SIZE - 1);
        }
        
        // Push element onto stack
        // Time Complexity: O(1)
        void push(int val){
            if(isFull()){
                cout<<"Stack Overflow! Cannot push "<<val<<endl;
                return;
            }
            
            top++;              // Increment top
            arr[top] = val;     // Add element at top
            cout<<"Pushed "<<val<<" onto stack"<<endl;
        }
        
        // Pop element from stack
        // Time Complexity: O(1)
        int pop(){
            if(isEmpty()){
                cout<<"Stack Underflow! Cannot pop"<<endl;
                return -1;
            }
            
            int val = arr[top]; // Get top element
            top--;              // Decrement top
            cout<<"Popped "<<val<<" from stack"<<endl;
            return val;
        }
        
        // Peek at top element without removing
        // Time Complexity: O(1)
        int peek(){
            if(isEmpty()){
                cout<<"Stack is empty"<<endl;
                return -1;
            }
            
            return arr[top];    // Return top element
        }
        
        // Display all elements in stack
        // Time Complexity: O(n)
        void display(){
            if(isEmpty()){
                cout<<"Stack is empty"<<endl;
                return;
            }
            
            cout<<"Stack (top to bottom): ";
            for(int i = top; i >= 0; i--){
                cout<<arr[i];
                if(i != 0) cout<<" -> ";
            }
            cout<<endl;
        }
        
        // Get current size of stack
        // Time Complexity: O(1)
        int size(){
            return top + 1;     // top is index, so size = top + 1
        }
};

// Node for Linked List based Stack
class Node{
    public:
        int data;
        Node* next;
        
        Node(int val){
            data = val;
            next = NULL;
        }
};

// Stack implementation using Linked List
// No size limit like array-based stack
class StackLinkedList{
    private:
        Node* top;          // Pointer to top node
        int count;          // Track number of elements
        
    public:
        // Constructor
        StackLinkedList(){
            top = NULL;
            count = 0;
        }
        
        // Check if stack is empty
        // Time Complexity: O(1)
        bool isEmpty(){
            return (top == NULL);
        }
        
        // Push element onto stack
        // Time Complexity: O(1)
        void push(int val){
            Node* newNode = new Node(val);
            newNode->next = top;        // New node points to current top
            top = newNode;              // Top now points to new node
            count++;
            cout<<"Pushed "<<val<<" onto stack"<<endl;
        }
        
        // Pop element from stack
        // Time Complexity: O(1)
        int pop(){
            if(isEmpty()){
                cout<<"Stack Underflow! Cannot pop"<<endl;
                return -1;
            }
            
            Node* temp = top;           // Store current top
            int val = temp->data;       // Get data
            top = top->next;            // Move top to next node
            delete temp;                // Free memory
            count--;
            cout<<"Popped "<<val<<" from stack"<<endl;
            return val;
        }
        
        // Peek at top element
        // Time Complexity: O(1)
        int peek(){
            if(isEmpty()){
                cout<<"Stack is empty"<<endl;
                return -1;
            }
            
            return top->data;
        }
        
        // Display all elements
        // Time Complexity: O(n)
        void display(){
            if(isEmpty()){
                cout<<"Stack is empty"<<endl;
                return;
            }
            
            Node* temp = top;
            cout<<"Stack (top to bottom): ";
            while(temp != NULL){
                cout<<temp->data;
                if(temp->next != NULL) cout<<" -> ";
                temp = temp->next;
            }
            cout<<endl;
        }
        
        // Get size of stack
        // Time Complexity: O(1)
        int size(){
            return count;
        }
        
        // Destructor
        ~StackLinkedList(){
            while(!isEmpty()){
                pop();
            }
        }
};

int main(){
    cout<<"===== Stack using Array ====="<<endl<<endl;
    
    StackArray arrayStack;
    
    // Testing array-based stack
    cout<<"--- Push Operations ---"<<endl;
    arrayStack.push(10);
    arrayStack.push(20);
    arrayStack.push(30);
    arrayStack.push(40);
    arrayStack.display();
    cout<<"Top element: "<<arrayStack.peek()<<endl;
    cout<<"Size: "<<arrayStack.size()<<endl<<endl;
    
    cout<<"--- Pop Operations ---"<<endl;
    arrayStack.pop();
    arrayStack.pop();
    arrayStack.display();
    cout<<"Size: "<<arrayStack.size()<<endl<<endl;
    
    cout<<"\n===== Stack using Linked List ====="<<endl<<endl;
    
    StackLinkedList listStack;
    
    // Testing linked list-based stack
    cout<<"--- Push Operations ---"<<endl;
    listStack.push(100);
    listStack.push(200);
    listStack.push(300);
    listStack.push(400);
    listStack.display();
    cout<<"Top element: "<<listStack.peek()<<endl;
    cout<<"Size: "<<listStack.size()<<endl<<endl;
    
    cout<<"--- Pop Operations ---"<<endl;
    listStack.pop();
    listStack.pop();
    listStack.display();
    cout<<"Size: "<<listStack.size()<<endl;
    
    return 0;
}

/*
Concepts Learned:
1. Stack follows LIFO (Last In First Out) principle
2. Two main implementations: Array-based and Linked List-based
3. Array-based: Fixed size, may cause overflow
4. Linked List-based: Dynamic size, no overflow (until memory runs out)
5. Main operations: push, pop, peek, isEmpty, isFull
6. All main operations are O(1) - constant time
7. top pointer/index tracks the top element
8. Stack Overflow: pushing when stack is full (array-based)
9. Stack Underflow: popping from empty stack

Key Points To Remember:
1. Stack = LIFO (Last element added is first to be removed)
2. push() adds element at top, pop() removes from top
3. peek() returns top element without removing it
4. Array-based pros: Simple, cache-friendly
5. Array-based cons: Fixed size, may waste memory
6. Linked List pros: Dynamic size, no overflow
7. Linked List cons: Extra memory for pointers, not cache-friendly
8. Always check isEmpty() before pop/peek
9. Always check isFull() before push (array-based)
10. top = -1 means empty (array), top = NULL means empty (linked list)

Real-World Applications:
1. Function call stack (recursion)
2. Undo/Redo functionality
3. Browser back button
4. Expression evaluation (infix to postfix)
5. Backtracking algorithms
6. Syntax parsing in compilers

Interview Tips:
- Know both implementations and their tradeoffs
- Practice: Balanced parentheses, next greater element, stock span
- Understand recursion uses stack internally
- Min/Max stack problems are common
- Know how to implement two stacks in one array
- Infix to postfix conversion is frequently asked
*/
