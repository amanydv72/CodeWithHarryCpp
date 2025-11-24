# Data Structures Implementation

This folder contains comprehensive implementations of fundamental data structures in C++ with detailed comments and explanations.

## Files Included

### 01_singly_linked_list.cpp
**Singly Linked List** - Linear data structure with unidirectional pointers
- Operations: Insert (beginning/end/position), Delete (beginning/end/position), Search, Display, Reverse
- Time Complexity: Insert/Delete at beginning O(1), at end O(n), Search O(n)
- Space Complexity: O(n)
- Key Features: Dynamic size, efficient insertion/deletion at beginning

### 02_doubly_linked_list.cpp
**Doubly Linked List** - Bidirectional linked list with prev and next pointers
- Operations: Insert (beginning/end/position), Delete (beginning/end/position), Display (forward/backward), Reverse
- Time Complexity: Insert/Delete at both ends O(1), at position O(n)
- Space Complexity: O(n)
- Key Features: Bidirectional traversal, faster end operations with tail pointer

### 03_stack.cpp
**Stack** - LIFO (Last In First Out) data structure
- Implementations: Array-based and Linked List-based
- Operations: Push, Pop, Peek, isEmpty, isFull
- Time Complexity: All operations O(1)
- Space Complexity: Array-based O(n), Linked List-based O(n)
- Applications: Function calls, undo/redo, expression evaluation, backtracking

### 04_queue.cpp
**Queue** - FIFO (First In First Out) data structure
- Implementations: Array-based, Linked List-based, Circular Queue
- Operations: Enqueue, Dequeue, getFront, getRear, isEmpty, isFull
- Time Complexity: All operations O(1)
- Space Complexity: O(n)
- Applications: CPU scheduling, printer queue, BFS, request handling

## How to Compile and Run

```bash
# Compile any file
g++ filename.cpp -o output

# Run
./output     # On Linux/Mac
output.exe   # On Windows
```

## Learning Path

1. Start with **Singly Linked List** - Foundation of dynamic data structures
2. Move to **Doubly Linked List** - Understand bidirectional pointers
3. Learn **Stack** - Important for recursion and backtracking
4. Study **Queue** - Essential for BFS and scheduling algorithms

## Key Concepts

### Linked Lists
- Dynamic memory allocation
- Pointer manipulation
- No random access (must traverse)
- Better than arrays for frequent insertions/deletions

### Stack
- LIFO principle
- Used in recursion (call stack)
- Expression evaluation
- Undo mechanisms

### Queue
- FIFO principle
- Circular queue prevents wasted space
- Used in BFS, scheduling
- Producer-consumer problems

## Interview Preparation

### Common Questions
1. Reverse a linked list (iterative and recursive)
2. Detect cycle in linked list
3. Find middle of linked list
4. Implement two stacks in one array
5. Implement queue using stacks
6. Check balanced parentheses using stack
7. LRU Cache (uses doubly linked list + hash map)

### Tips
- Always handle edge cases: empty list, single element, NULL pointers
- Draw diagrams to visualize pointer changes
- Practice without looking at code
- Understand time and space complexity
- Know advantages and disadvantages of each structure

## Complexity Comparison

| Operation | Singly LL | Doubly LL | Stack | Queue |
|-----------|-----------|-----------|-------|-------|
| Insert Front | O(1) | O(1) | O(1) | O(1) |
| Insert End | O(n) | O(1) | N/A | O(1) |
| Delete Front | O(1) | O(1) | O(1) | O(1) |
| Delete End | O(n) | O(1) | N/A | N/A |
| Search | O(n) | O(n) | O(n) | O(n) |
| Access | O(n) | O(n) | O(1) | O(1) |

## Real-World Applications

- **Linked Lists**: Music playlist, browser history, image viewer
- **Stack**: Browser back button, undo/redo, recursion, DFS
- **Queue**: Print spooler, keyboard buffer, BFS, call center systems

All implementations include comprehensive comments explaining each operation, time complexity, and practical use cases.
