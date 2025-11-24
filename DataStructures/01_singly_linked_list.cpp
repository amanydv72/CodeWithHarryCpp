#include<iostream>
using namespace std;

// Node structure for Singly Linked List
// Each node contains data and pointer to next node
class Node{
    public:
        int data;           // Data stored in the node
        Node* next;         // Pointer to the next node in the list
        
        // Constructor to initialize node with data
        Node(int val){
            data = val;     // Setting the data value
            next = NULL;    // Initially next points to NULL (no next node)
        }
};

// Singly Linked List class with various operations
class SinglyLinkedList{
    private:
        Node* head;         // Pointer to the first node of the list
        
    public:
        // Constructor to initialize empty list
        SinglyLinkedList(){
            head = NULL;    // Initially list is empty, head is NULL
        }
        
        // Insert at the beginning of the list
        // Time Complexity: O(1) - Constant time
        void insertAtBeginning(int val){
            Node* newNode = new Node(val);      // Creating new node with given value
            newNode->next = head;               // New node points to current head
            head = newNode;                     // Head now points to new node
            cout<<"Inserted "<<val<<" at beginning"<<endl;
        }
        
        // Insert at the end of the list
        // Time Complexity: O(n) - Need to traverse entire list
        void insertAtEnd(int val){
            Node* newNode = new Node(val);      // Creating new node
            
            if(head == NULL){                   // If list is empty
                head = newNode;                 // New node becomes head
                cout<<"Inserted "<<val<<" at end (first node)"<<endl;
                return;
            }
            
            // Traversing to the last node
            Node* temp = head;
            while(temp->next != NULL){          // Moving until we reach last node
                temp = temp->next;
            }
            temp->next = newNode;               // Last node now points to new node
            cout<<"Inserted "<<val<<" at end"<<endl;
        }
        
        // Insert at specific position (1-indexed)
        // Time Complexity: O(n) - May need to traverse to position
        void insertAtPosition(int val, int pos){
            if(pos < 1){
                cout<<"Invalid position"<<endl;
                return;
            }
            
            if(pos == 1){                       // If inserting at beginning
                insertAtBeginning(val);
                return;
            }
            
            Node* newNode = new Node(val);
            Node* temp = head;
            
            // Traversing to position-1
            for(int i = 1; i < pos-1 && temp != NULL; i++){
                temp = temp->next;
            }
            
            if(temp == NULL){                   // If position is beyond list length
                cout<<"Position out of bounds"<<endl;
                delete newNode;                 // Freeing allocated memory
                return;
            }
            
            newNode->next = temp->next;         // New node points to next node
            temp->next = newNode;               // Previous node points to new node
            cout<<"Inserted "<<val<<" at position "<<pos<<endl;
        }
        
        // Delete from beginning
        // Time Complexity: O(1) - Constant time
        void deleteFromBeginning(){
            if(head == NULL){                   // If list is empty
                cout<<"List is empty, cannot delete"<<endl;
                return;
            }
            
            Node* temp = head;                  // Storing head in temp
            head = head->next;                  // Moving head to next node
            cout<<"Deleted "<<temp->data<<" from beginning"<<endl;
            delete temp;                        // Freeing memory
        }
        
        // Delete from end
        // Time Complexity: O(n) - Need to traverse to second last node
        void deleteFromEnd(){
            if(head == NULL){                   // If list is empty
                cout<<"List is empty, cannot delete"<<endl;
                return;
            }
            
            if(head->next == NULL){             // If only one node exists
                cout<<"Deleted "<<head->data<<" from end"<<endl;
                delete head;
                head = NULL;
                return;
            }
            
            // Traversing to second last node
            Node* temp = head;
            while(temp->next->next != NULL){    // Stop at second last node
                temp = temp->next;
            }
            
            cout<<"Deleted "<<temp->next->data<<" from end"<<endl;
            delete temp->next;                  // Deleting last node
            temp->next = NULL;                  // Second last becomes last
        }
        
        // Delete from specific position
        // Time Complexity: O(n) - May need to traverse to position
        void deleteFromPosition(int pos){
            if(head == NULL){
                cout<<"List is empty"<<endl;
                return;
            }
            
            if(pos < 1){
                cout<<"Invalid position"<<endl;
                return;
            }
            
            if(pos == 1){                       // Deleting first node
                deleteFromBeginning();
                return;
            }
            
            Node* temp = head;
            // Traversing to position-1
            for(int i = 1; i < pos-1 && temp->next != NULL; i++){
                temp = temp->next;
            }
            
            if(temp->next == NULL){             // If position doesn't exist
                cout<<"Position out of bounds"<<endl;
                return;
            }
            
            Node* nodeToDelete = temp->next;    // Node to be deleted
            temp->next = nodeToDelete->next;    // Linking previous to next
            cout<<"Deleted "<<nodeToDelete->data<<" from position "<<pos<<endl;
            delete nodeToDelete;                // Freeing memory
        }
        
        // Search for a value in the list
        // Time Complexity: O(n) - May need to traverse entire list
        bool search(int val){
            Node* temp = head;
            int position = 1;
            
            while(temp != NULL){                // Traversing the list
                if(temp->data == val){          // If value found
                    cout<<"Found "<<val<<" at position "<<position<<endl;
                    return true;
                }
                temp = temp->next;
                position++;
            }
            
            cout<<val<<" not found in the list"<<endl;
            return false;
        }
        
        // Display the entire list
        // Time Complexity: O(n) - Traverse entire list
        void display(){
            if(head == NULL){                   // If list is empty
                cout<<"List is empty"<<endl;
                return;
            }
            
            Node* temp = head;
            cout<<"List: ";
            while(temp != NULL){                // Traversing and printing
                cout<<temp->data;
                if(temp->next != NULL){
                    cout<<" -> ";               // Arrow between nodes
                }
                temp = temp->next;
            }
            cout<<" -> NULL"<<endl;             // End of list
        }
        
        // Get length of the list
        // Time Complexity: O(n) - Count all nodes
        int getLength(){
            int count = 0;
            Node* temp = head;
            
            while(temp != NULL){                // Counting nodes
                count++;
                temp = temp->next;
            }
            
            return count;
        }
        
        // Reverse the linked list
        // Time Complexity: O(n) - Traverse once
        void reverse(){
            Node* prev = NULL;                  // Previous node pointer
            Node* current = head;               // Current node pointer
            Node* next = NULL;                  // Next node pointer
            
            while(current != NULL){
                next = current->next;           // Store next node
                current->next = prev;           // Reverse the link
                prev = current;                 // Move prev forward
                current = next;                 // Move current forward
            }
            
            head = prev;                        // New head is the last node
            cout<<"List reversed successfully"<<endl;
        }
        
        // Destructor to free all nodes
        ~SinglyLinkedList(){
            Node* temp;
            while(head != NULL){
                temp = head;
                head = head->next;
                delete temp;
            }
        }
};

int main(){
    SinglyLinkedList list;
    
    cout<<"===== Singly Linked List Operations ====="<<endl<<endl;
    
    // Testing insertions
    cout<<"--- Insert Operations ---"<<endl;
    list.insertAtEnd(10);
    list.insertAtEnd(20);
    list.insertAtEnd(30);
    list.insertAtBeginning(5);
    list.insertAtPosition(15, 3);
    list.display();
    cout<<"Length: "<<list.getLength()<<endl<<endl;
    
    // Testing search
    cout<<"--- Search Operations ---"<<endl;
    list.search(15);
    list.search(100);
    cout<<endl;
    
    // Testing deletions
    cout<<"--- Delete Operations ---"<<endl;
    list.deleteFromBeginning();
    list.display();
    list.deleteFromEnd();
    list.display();
    list.deleteFromPosition(2);
    list.display();
    cout<<endl;
    
    // Testing reverse
    cout<<"--- Reverse Operation ---"<<endl;
    list.reverse();
    list.display();
    
    return 0;
}

/*
Concepts Learned:
1. Singly Linked List is a linear data structure with nodes containing data and next pointer
2. Dynamic memory allocation using 'new' keyword
3. Head pointer tracks the beginning of the list
4. Each node points to the next node, last node points to NULL
5. Insert operations: Beginning O(1), End O(n), Position O(n)
6. Delete operations: Beginning O(1), End O(n), Position O(n)
7. Search operation is O(n) as we may need to traverse entire list
8. Reversing involves changing next pointers direction

Key Points To Remember:
1. Always check if head is NULL before operations
2. Use temporary pointers to avoid losing references
3. Free memory using delete to prevent memory leaks
4. Insertion at beginning is fastest (O(1)), at end is slowest (O(n))
5. Need to traverse to second-last node to delete last node
6. Reversing requires three pointers: prev, current, next
7. Linked lists are dynamic - size can grow/shrink at runtime
8. Better than arrays for frequent insertions/deletions at beginning
9. No random access - must traverse from head to reach any position
10. Space complexity: O(n) where n is number of nodes

Interview Tips:
- Always handle edge cases: empty list, single node, position out of bounds
- Know time complexity of each operation
- Practice reversing linked list (very common interview question)
- Understand difference between singly and doubly linked lists
*/
