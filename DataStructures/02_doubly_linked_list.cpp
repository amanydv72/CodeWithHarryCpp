#include<iostream>
using namespace std;

// Node structure for Doubly Linked List
// Each node has data, pointer to next node, and pointer to previous node
class Node{
    public:
        int data;           // Data stored in the node
        Node* next;         // Pointer to the next node
        Node* prev;         // Pointer to the previous node
        
        // Constructor to initialize node
        Node(int val){
            data = val;
            next = NULL;    // Initially no next node
            prev = NULL;    // Initially no previous node
        }
};

// Doubly Linked List class with bidirectional traversal
class DoublyLinkedList{
    private:
        Node* head;         // Pointer to first node
        Node* tail;         // Pointer to last node (makes end operations faster)
        
    public:
        // Constructor
        DoublyLinkedList(){
            head = NULL;
            tail = NULL;
        }
        
        // Insert at the beginning
        // Time Complexity: O(1) - Constant time
        void insertAtBeginning(int val){
            Node* newNode = new Node(val);
            
            if(head == NULL){                   // If list is empty
                head = tail = newNode;          // Both head and tail point to new node
            }
            else{
                newNode->next = head;           // New node points to current head
                head->prev = newNode;           // Current head's prev points to new node
                head = newNode;                 // Head now points to new node
            }
            cout<<"Inserted "<<val<<" at beginning"<<endl;
        }
        
        // Insert at the end
        // Time Complexity: O(1) - We have tail pointer
        void insertAtEnd(int val){
            Node* newNode = new Node(val);
            
            if(tail == NULL){                   // If list is empty
                head = tail = newNode;
            }
            else{
                tail->next = newNode;           // Current tail points to new node
                newNode->prev = tail;           // New node's prev points to current tail
                tail = newNode;                 // Tail now points to new node
            }
            cout<<"Inserted "<<val<<" at end"<<endl;
        }
        
        // Insert at specific position (1-indexed)
        // Time Complexity: O(n)
        void insertAtPosition(int val, int pos){
            if(pos < 1){
                cout<<"Invalid position"<<endl;
                return;
            }
            
            if(pos == 1){
                insertAtBeginning(val);
                return;
            }
            
            Node* newNode = new Node(val);
            Node* temp = head;
            
            // Traverse to position-1
            for(int i = 1; i < pos-1 && temp != NULL; i++){
                temp = temp->next;
            }
            
            if(temp == NULL){                   // Position beyond list
                cout<<"Position out of bounds"<<endl;
                delete newNode;
                return;
            }
            
            if(temp->next == NULL){             // Inserting at end
                insertAtEnd(val);
                delete newNode;
                return;
            }
            
            // Inserting in middle
            newNode->next = temp->next;         // New node points to next node
            newNode->prev = temp;               // New node's prev points to current node
            temp->next->prev = newNode;         // Next node's prev points to new node
            temp->next = newNode;               // Current node points to new node
            
            cout<<"Inserted "<<val<<" at position "<<pos<<endl;
        }
        
        // Delete from beginning
        // Time Complexity: O(1)
        void deleteFromBeginning(){
            if(head == NULL){
                cout<<"List is empty"<<endl;
                return;
            }
            
            Node* temp = head;
            
            if(head == tail){                   // Only one node
                head = tail = NULL;
            }
            else{
                head = head->next;              // Move head to next node
                head->prev = NULL;              // New head's prev is NULL
            }
            
            cout<<"Deleted "<<temp->data<<" from beginning"<<endl;
            delete temp;
        }
        
        // Delete from end
        // Time Complexity: O(1) - We have tail pointer
        void deleteFromEnd(){
            if(tail == NULL){
                cout<<"List is empty"<<endl;
                return;
            }
            
            Node* temp = tail;
            
            if(head == tail){                   // Only one node
                head = tail = NULL;
            }
            else{
                tail = tail->prev;              // Move tail to previous node
                tail->next = NULL;              // New tail's next is NULL
            }
            
            cout<<"Deleted "<<temp->data<<" from end"<<endl;
            delete temp;
        }
        
        // Delete from specific position
        // Time Complexity: O(n)
        void deleteFromPosition(int pos){
            if(head == NULL){
                cout<<"List is empty"<<endl;
                return;
            }
            
            if(pos < 1){
                cout<<"Invalid position"<<endl;
                return;
            }
            
            if(pos == 1){
                deleteFromBeginning();
                return;
            }
            
            Node* temp = head;
            
            // Traverse to position
            for(int i = 1; i < pos && temp != NULL; i++){
                temp = temp->next;
            }
            
            if(temp == NULL){
                cout<<"Position out of bounds"<<endl;
                return;
            }
            
            if(temp == tail){                   // Deleting last node
                deleteFromEnd();
                return;
            }
            
            // Deleting from middle
            temp->prev->next = temp->next;      // Previous node skips current node
            temp->next->prev = temp->prev;      // Next node's prev points to previous
            
            cout<<"Deleted "<<temp->data<<" from position "<<pos<<endl;
            delete temp;
        }
        
        // Display forward (head to tail)
        // Time Complexity: O(n)
        void displayForward(){
            if(head == NULL){
                cout<<"List is empty"<<endl;
                return;
            }
            
            Node* temp = head;
            cout<<"Forward: NULL <-> ";
            while(temp != NULL){
                cout<<temp->data;
                if(temp->next != NULL){
                    cout<<" <-> ";
                }
                temp = temp->next;
            }
            cout<<" <-> NULL"<<endl;
        }
        
        // Display backward (tail to head)
        // Time Complexity: O(n)
        // This is ONLY possible in doubly linked list
        void displayBackward(){
            if(tail == NULL){
                cout<<"List is empty"<<endl;
                return;
            }
            
            Node* temp = tail;
            cout<<"Backward: NULL <-> ";
            while(temp != NULL){
                cout<<temp->data;
                if(temp->prev != NULL){
                    cout<<" <-> ";
                }
                temp = temp->prev;
            }
            cout<<" <-> NULL"<<endl;
        }
        
        // Search for a value
        // Time Complexity: O(n)
        bool search(int val){
            Node* temp = head;
            int position = 1;
            
            while(temp != NULL){
                if(temp->data == val){
                    cout<<"Found "<<val<<" at position "<<position<<endl;
                    return true;
                }
                temp = temp->next;
                position++;
            }
            
            cout<<val<<" not found"<<endl;
            return false;
        }
        
        // Get length
        // Time Complexity: O(n)
        int getLength(){
            int count = 0;
            Node* temp = head;
            
            while(temp != NULL){
                count++;
                temp = temp->next;
            }
            
            return count;
        }
        
        // Reverse the doubly linked list
        // Time Complexity: O(n)
        void reverse(){
            if(head == NULL){
                cout<<"List is empty"<<endl;
                return;
            }
            
            Node* current = head;
            Node* temp = NULL;
            
            // Swap next and prev pointers for all nodes
            while(current != NULL){
                temp = current->prev;           // Store prev
                current->prev = current->next;  // Swap prev with next
                current->next = temp;           // Swap next with prev
                current = current->prev;        // Move to next node (which is now prev)
            }
            
            // Swap head and tail
            temp = head;
            head = tail;
            tail = temp;
            
            cout<<"List reversed successfully"<<endl;
        }
        
        // Destructor
        ~DoublyLinkedList(){
            Node* temp;
            while(head != NULL){
                temp = head;
                head = head->next;
                delete temp;
            }
        }
};

int main(){
    DoublyLinkedList list;
    
    cout<<"===== Doubly Linked List Operations ====="<<endl<<endl;
    
    // Testing insertions
    cout<<"--- Insert Operations ---"<<endl;
    list.insertAtEnd(10);
    list.insertAtEnd(20);
    list.insertAtEnd(30);
    list.insertAtBeginning(5);
    list.insertAtPosition(15, 3);
    list.displayForward();
    list.displayBackward();
    cout<<"Length: "<<list.getLength()<<endl<<endl;
    
    // Testing search
    cout<<"--- Search Operations ---"<<endl;
    list.search(15);
    list.search(100);
    cout<<endl;
    
    // Testing deletions
    cout<<"--- Delete Operations ---"<<endl;
    list.deleteFromBeginning();
    list.displayForward();
    list.deleteFromEnd();
    list.displayForward();
    list.deleteFromPosition(2);
    list.displayForward();
    cout<<endl;
    
    // Testing reverse
    cout<<"--- Reverse Operation ---"<<endl;
    list.reverse();
    list.displayForward();
    list.displayBackward();
    
    return 0;
}

/*
Concepts Learned:
1. Doubly Linked List has bidirectional pointers (next and prev)
2. Maintains both head and tail pointers for efficient operations
3. Can traverse in both directions (forward and backward)
4. Each node has three parts: data, next pointer, prev pointer
5. Operations at both ends are O(1) due to tail pointer
6. More memory overhead than singly linked list (extra prev pointer)
7. Easier deletion as we can access previous node directly
8. Reversing involves swapping next and prev pointers

Key Points To Remember:
1. Doubly linked list uses more memory than singly linked list
2. Insertion/deletion at both ends is O(1) - faster than singly linked list
3. Can traverse backward - not possible in singly linked list
4. Each node needs both next and prev pointers updated
5. Tail pointer eliminates need to traverse for end operations
6. Deletion is easier - can directly access previous node
7. Useful when bidirectional traversal is needed
8. NULL <-> Node1 <-> Node2 <-> Node3 <-> NULL structure
9. Always update both next and prev pointers during insertion/deletion
10. Reversing just swaps next/prev pointers and head/tail

Interview Tips:
- Know advantages over singly linked list: bidirectional, faster end operations
- Understand the tradeoff: more memory for extra pointer
- Practice insertion/deletion with proper pointer updates
- Remember to update both head and tail when needed
- Common use case: Browser history (back/forward navigation)
- LRU Cache implementation often uses doubly linked list
*/
