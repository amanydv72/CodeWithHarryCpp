#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// ===== FORK() SYSTEM CALL BASICS =====
// Platform: Linux (POSIX)
// Compile: gcc 01_fork_basic.c -o 01_fork_basic
// Run: ./01_fork_basic

// fork() creates a new process by duplicating the calling process
// Returns:
// - Child process: returns 0
// - Parent process: returns child's PID
// - Error: returns -1

int main() {
    printf("========== FORK() BASICS ==========\n\n");
    
    printf("Before fork() - PID: %d\n\n", getpid());
    
    // === Example 1: Simple fork ===
    printf("--- Example 1: Simple Fork ---\n");
    
    pid_t pid = fork();  // Create child process
    
    if(pid < 0) {
        // Fork failed
        perror("fork failed");
        exit(1);
    }
    else if(pid == 0) {
        // Child process
        printf("CHILD: My PID is %d\n", getpid());
        printf("CHILD: My parent's PID is %d\n", getppid());
        printf("CHILD: fork() returned %d\n", pid);
    }
    else {
        // Parent process
        printf("PARENT: My PID is %d\n", getpid());
        printf("PARENT: Child's PID is %d\n", pid);
        printf("PARENT: fork() returned %d\n", pid);
        
        // Wait for child to finish
        wait(NULL);
        printf("PARENT: Child finished\n");
    }
    
    printf("\n");
    
    // === Example 2: Multiple forks ===
    printf("--- Example 2: Fork Chain ---\n");
    
    pid_t pid1 = fork();
    
    if(pid1 == 0) {
        // First child
        printf("First Child: PID = %d, Parent = %d\n", getpid(), getppid());
        
        pid_t pid2 = fork();  // First child creates second child
        
        if(pid2 == 0) {
            // Grandchild (child of first child)
            printf("Grandchild: PID = %d, Parent = %d\n", getpid(), getppid());
        }
        else {
            wait(NULL);  // First child waits for grandchild
        }
    }
    else {
        // Parent
        wait(NULL);  // Wait for first child
    }
    
    printf("\n");
    
    // === Example 3: Shared variables ===
    printf("--- Example 3: Memory Separation ---\n");
    
    int shared_var = 100;
    
    pid = fork();
    
    if(pid == 0) {
        // Child modifies variable
        printf("CHILD: Before modification, shared_var = %d\n", shared_var);
        shared_var = 200;
        printf("CHILD: After modification, shared_var = %d\n", shared_var);
    }
    else {
        // Parent checks variable after child terminates
        wait(NULL);
        printf("PARENT: After child terminates, shared_var = %d\n", shared_var);
        printf("PARENT: Variable NOT modified (separate memory space)\n");
    }
    
    printf("\n");
    
    // === Example 4: Fork tree ===
    printf("--- Example 4: Process Tree (2 forks create 4 processes) ---\n");
    
    printf("Process %d: Before first fork\n", getpid());
    
    fork();  // Creates 2 processes (1 parent, 1 child)
    
    printf("Process %d: After first fork\n", getpid());
    
    fork();  // Each of 2 processes creates child = 4 total
    
    printf("Process %d: After second fork\n", getpid());
    
    // Wait for all children
    while(wait(NULL) > 0);
    
    printf("\n");
    
    printf("========== SUMMARY ==========\n");
    printf("All fork examples completed\n");
    
    return 0;
}

/*
Concepts Learned:
1. fork() - creates duplicate process (child)
2. Process ID (PID) - unique identifier for each process
3. Parent Process ID (PPID) - PID of parent
4. getpid() - get current process ID
5. getppid() - get parent process ID
6. Child inherits copy of parent's memory (not shared!)
7. Both processes continue from fork() point
8. wait() - parent waits for child termination

Key Points To Remember:
1. fork() returns TWICE:
   - Returns 0 in child process
   - Returns child's PID in parent
   - Returns -1 on error

2. After fork(), two processes run concurrently:
   - Both have separate memory spaces
   - Child is copy of parent at fork() moment
   - Changes in one don't affect the other

3. Child inherits from parent:
   - Code segment (instructions)
   - Data segment (globals, heap)
   - Stack
   - Open file descriptors
   - Environment variables

4. Child gets NEW:
   - Process ID (PID)
   - Parent Process ID (PPID)
   - Resource counters reset

5. Number of processes created by n forks:
   - n=1: 2 processes (1 parent + 1 child)
   - n=2: 4 processes (exponential growth)
   - n=k: 2^k processes

6. Execution order is non-deterministic:
   - OS scheduler decides which runs first
   - Don't assume parent runs before/after child

Memory After Fork:
Before fork:
    Parent Memory: [Code][Data][Stack]

After fork:
    Parent Memory: [Code][Data][Stack]
    Child Memory:  [Code][Data][Stack] (COPY, not shared!)

Fork Return Values:
Situation        | Parent gets      | Child gets
-----------------|------------------|-------------
Success          | Child's PID (>0) | 0
Error            | -1               | N/A (no child created)

Common Interview Questions:
1. What does fork() do?
   - Creates new process by duplicating calling process

2. What does fork() return?
   - Child: 0
   - Parent: child's PID
   - Error: -1

3. How many processes created by n fork() calls?
   - 2^n total processes

4. Do parent and child share memory?
   - NO! Child gets COPY of parent's memory (COW optimization)

5. What does child process inherit?
   - Memory copy, file descriptors, environment
   - NOT: PID, PPID, locks, timers

6. What is Copy-On-Write (COW)?
   - Optimization: memory copied only when modified
   - Initially both share same physical pages

7. Can child run before parent?
   - YES! Execution order is non-deterministic

8. What happens if parent terminates before child?
   - Child becomes orphan, adopted by init (PID 1)

9. How to make parent wait for child?
   - Use wait() or waitpid() system call

Interview Tips:
- Draw process tree diagrams
- Calculate number of processes for multiple forks
- Explain memory separation clearly
- Mention Copy-On-Write optimization
- Discuss use cases: shell, web servers

Fork Calculation Example:
fork();
fork();
fork();

Process tree:
       P0 (original)
      /  \
    P1    P2
   /  \  /  \
  P3 P4 P5 P6

Total: 2^3 = 8 processes

Common Pitfalls:
1. Assuming execution order
2. Thinking memory is shared (it's not!)
3. Not handling fork() errors
4. Creating too many processes (fork bomb)
5. Not waiting for children (zombies)

Best Practices:
1. Always check fork() return value
2. Use wait() to prevent zombie processes
3. Distinguish parent/child code clearly
4. Be careful with multiple forks (exponential growth)
5. Handle errors appropriately

Real-World Usage:
1. Shell commands (bash forks for each command)
2. Web servers (fork per request - older model)
3. Daemon processes
4. Process pools
5. Parallel processing

Fork vs Thread:
Feature          | Fork (Process)    | Thread
-----------------|-------------------|------------------
Memory           | Separate copy     | Shared
Creation time    | Slower            | Faster
Communication    | IPC needed        | Direct (shared mem)
Isolation        | Strong            | Weak
Overhead         | Higher            | Lower

Compilation:
gcc 01_fork_basic.c -o 01_fork_basic

Execution:
./01_fork_basic

Expected Output:
- Example 1 shows parent and child with different PIDs
- Example 2 demonstrates fork chain (3 generations)
- Example 3 proves memory is not shared
- Example 4 creates 4 processes from 2 forks
- All processes run concurrently
*/
