#include<iostream>
#define MAX_SIZE 100
using namespace std;

// Queue implementation using Array
// FIFO - First In First Out principle
class QueueArray{
    private:
        int arr[MAX_SIZE];  // Array to store queue elements
        int front;          // Index of front element
        int rear;           // Index of rear element
        int count;          // Number of elements in queue
        
    public:
        // Constructor
        QueueArray(){
            front = 0;
            rear = -1;
            count = 0;
        }
        
        // Check if queue is empty
        // Time Complexity: O(1)
        bool isEmpty(){
            return (count == 0);
        }
        
        // Check if queue is full
        // Time Complexity: O(1)
        bool isFull(){
            return (count == MAX_SIZE);
        }
        
        // Add element to rear of queue
        // Time Complexity: O(1)
        void enqueue(int val){
            if(isFull()){
                cout<<"Queue Overflow! Cannot enqueue "<<val<<endl;
                return;
            }
            
            rear = (rear + 1) % MAX_SIZE;   // Circular increment
            arr[rear] = val;
            count++;
            cout<<"Enqueued "<<val<<endl;
        }
        
        // Remove element from front of queue
        // Time Complexity: O(1)
        int dequeue(){
            if(isEmpty()){
                cout<<"Queue Underflow! Cannot dequeue"<<endl;
                return -1;
            }
            
            int val = arr[front];
            front = (front + 1) % MAX_SIZE; // Circular increment
            count--;
            cout<<"Dequeued "<<val<<endl;
            return val;
        }
        
        // Get front element without removing
        // Time Complexity: O(1)
        int getFront(){
            if(isEmpty()){
                cout<<"Queue is empty"<<endl;
                return -1;
            }
            
            return arr[front];
        }
        
        // Get rear element
        // Time Complexity: O(1)
        int getRear(){
            if(isEmpty()){
                cout<<"Queue is empty"<<endl;
                return -1;
            }
            
            return arr[rear];
        }
        
        // Display queue elements
        // Time Complexity: O(n)
        void display(){
            if(isEmpty()){
                cout<<"Queue is empty"<<endl;
                return;
            }
            
            cout<<"Queue (front to rear): ";
            int i = front;
            for(int j = 0; j < count; j++){
                cout<<arr[i];
                if(j < count-1) cout<<" <- ";
                i = (i + 1) % MAX_SIZE;     // Circular traversal
            }
            cout<<endl;
        }
        
        // Get size of queue
        // Time Complexity: O(1)
        int size(){
            return count;
        }
};

// Node for Linked List based Queue
class Node{
    public:
        int data;
        Node* next;
        
        Node(int val){
            data = val;
            next = NULL;
        }
};

// Queue implementation using Linked List
class QueueLinkedList{
    private:
        Node* front;        // Pointer to front node
        Node* rear;         // Pointer to rear node
        int count;          // Number of elements
        
    public:
        // Constructor
        QueueLinkedList(){
            front = NULL;
            rear = NULL;
            count = 0;
        }
        
        // Check if queue is empty
        // Time Complexity: O(1)
        bool isEmpty(){
            return (front == NULL);
        }
        
        // Add element to rear
        // Time Complexity: O(1)
        void enqueue(int val){
            Node* newNode = new Node(val);
            
            if(isEmpty()){
                front = rear = newNode;     // First element
            }
            else{
                rear->next = newNode;       // Link new node at rear
                rear = newNode;             // Update rear
            }
            
            count++;
            cout<<"Enqueued "<<val<<endl;
        }
        
        // Remove element from front
        // Time Complexity: O(1)
        int dequeue(){
            if(isEmpty()){
                cout<<"Queue Underflow! Cannot dequeue"<<endl;
                return -1;
            }
            
            Node* temp = front;
            int val = temp->data;
            front = front->next;            // Move front to next
            
            if(front == NULL){              // Queue became empty
                rear = NULL;
            }
            
            delete temp;
            count--;
            cout<<"Dequeued "<<val<<endl;
            return val;
        }
        
        // Get front element
        // Time Complexity: O(1)
        int getFront(){
            if(isEmpty()){
                cout<<"Queue is empty"<<endl;
                return -1;
            }
            
            return front->data;
        }
        
        // Get rear element
        // Time Complexity: O(1)
        int getRear(){
            if(isEmpty()){
                cout<<"Queue is empty"<<endl;
                return -1;
            }
            
            return rear->data;
        }
        
        // Display queue elements
        // Time Complexity: O(n)
        void display(){
            if(isEmpty()){
                cout<<"Queue is empty"<<endl;
                return;
            }
            
            Node* temp = front;
            cout<<"Queue (front to rear): ";
            while(temp != NULL){
                cout<<temp->data;
                if(temp->next != NULL) cout<<" <- ";
                temp = temp->next;
            }
            cout<<endl;
        }
        
        // Get size
        // Time Complexity: O(1)
        int size(){
            return count;
        }
        
        // Destructor
        ~QueueLinkedList(){
            while(!isEmpty()){
                dequeue();
            }
        }
};

// Circular Queue using Array (more efficient)
class CircularQueue{
    private:
        int arr[MAX_SIZE];
        int front;
        int rear;
        int count;
        
    public:
        CircularQueue(){
            front = 0;
            rear = MAX_SIZE - 1;    // rear starts before front
            count = 0;
        }
        
        bool isEmpty(){
            return (count == 0);
        }
        
        bool isFull(){
            return (count == MAX_SIZE);
        }
        
        void enqueue(int val){
            if(isFull()){
                cout<<"Queue is full"<<endl;
                return;
            }
            
            rear = (rear + 1) % MAX_SIZE;   // Wrap around
            arr[rear] = val;
            count++;
            cout<<"Enqueued "<<val<<endl;
        }
        
        int dequeue(){
            if(isEmpty()){
                cout<<"Queue is empty"<<endl;
                return -1;
            }
            
            int val = arr[front];
            front = (front + 1) % MAX_SIZE; // Wrap around
            count--;
            cout<<"Dequeued "<<val<<endl;
            return val;
        }
        
        void display(){
            if(isEmpty()){
                cout<<"Queue is empty"<<endl;
                return;
            }
            
            cout<<"Circular Queue: ";
            int i = front;
            for(int j = 0; j < count; j++){
                cout<<arr[i]<<" ";
                i = (i + 1) % MAX_SIZE;
            }
            cout<<endl;
        }
};

int main(){
    cout<<"===== Queue using Array ====="<<endl<<endl;
    
    QueueArray arrayQueue;
    
    // Testing array-based queue
    cout<<"--- Enqueue Operations ---"<<endl;
    arrayQueue.enqueue(10);
    arrayQueue.enqueue(20);
    arrayQueue.enqueue(30);
    arrayQueue.enqueue(40);
    arrayQueue.display();
    cout<<"Front: "<<arrayQueue.getFront()<<endl;
    cout<<"Rear: "<<arrayQueue.getRear()<<endl;
    cout<<"Size: "<<arrayQueue.size()<<endl<<endl;
    
    cout<<"--- Dequeue Operations ---"<<endl;
    arrayQueue.dequeue();
    arrayQueue.dequeue();
    arrayQueue.display();
    cout<<"Size: "<<arrayQueue.size()<<endl<<endl;
    
    cout<<"\n===== Queue using Linked List ====="<<endl<<endl;
    
    QueueLinkedList listQueue;
    
    // Testing linked list-based queue
    cout<<"--- Enqueue Operations ---"<<endl;
    listQueue.enqueue(100);
    listQueue.enqueue(200);
    listQueue.enqueue(300);
    listQueue.enqueue(400);
    listQueue.display();
    cout<<"Front: "<<listQueue.getFront()<<endl;
    cout<<"Rear: "<<listQueue.getRear()<<endl;
    cout<<"Size: "<<listQueue.size()<<endl<<endl;
    
    cout<<"--- Dequeue Operations ---"<<endl;
    listQueue.dequeue();
    listQueue.dequeue();
    listQueue.display();
    cout<<"Size: "<<listQueue.size()<<endl<<endl;
    
    cout<<"\n===== Circular Queue ====="<<endl<<endl;
    
    CircularQueue circularQueue;
    circularQueue.enqueue(1);
    circularQueue.enqueue(2);
    circularQueue.enqueue(3);
    circularQueue.display();
    circularQueue.dequeue();
    circularQueue.enqueue(4);
    circularQueue.enqueue(5);
    circularQueue.display();
    
    return 0;
}

/*
Concepts Learned:
1. Queue follows FIFO (First In First Out) principle
2. Two main implementations: Array-based and Linked List-based
3. Array-based uses front and rear indices
4. Circular queue prevents wasted space in array
5. Main operations: enqueue (add), dequeue (remove), getFront, getRear
6. All operations are O(1) - constant time
7. Enqueue adds at rear, dequeue removes from front
8. Circular queue uses modulo (%) for wraparound

Key Points To Remember:
1. Queue = FIFO (First element added is first to be removed)
2. enqueue() adds at rear, dequeue() removes from front
3. getFront() returns front without removing
4. Array-based: Simple but can waste space (circular fixes this)
5. Linked List-based: Dynamic size, no wasted space
6. Circular queue: (index + 1) % MAX_SIZE for wraparound
7. Both front and rear pointers needed
8. Always check isEmpty() before dequeue
9. Always check isFull() before enqueue (array-based)
10. Linked list needs to update rear pointer correctly

Real-World Applications:
1. CPU scheduling
2. Printer queue (print jobs)
3. BFS (Breadth First Search) in graphs
4. Handling requests in web servers
5. Call center systems
6. IO Buffers
7. Playlist management

Interview Tips:
- Know difference between queue and stack (FIFO vs LIFO)
- Understand circular queue advantage over linear queue
- Practice: Generate binary numbers, first non-repeating character
- Know priority queue (usually heap-based)
- Deque (double-ended queue) allows insertion/deletion at both ends
- Implement queue using two stacks (common interview question)
- Time complexity of all operations should be O(1)
*/
