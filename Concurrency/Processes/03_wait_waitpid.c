#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// ===== WAIT() AND WAITPID() SYSTEM CALLS =====
// Platform: Linux (POSIX)
// Compile: gcc 03_wait_waitpid.c -o 03_wait_waitpid
// Run: ./03_wait_waitpid

// wait() - parent waits for ANY child to terminate
// waitpid() - parent waits for SPECIFIC child
// Prevents zombie processes and retrieves exit status

int main() {
    printf("========== WAIT() AND WAITPID() ==========\n\n");
    
    // === Example 1: Basic wait() ===
    printf("--- Example 1: Basic wait() ---\n");
    
    pid_t pid = fork();
    
    if(pid == 0) {
        // Child
        printf("CHILD: PID = %d, sleeping 2 seconds...\n", getpid());
        sleep(2);
        printf("CHILD: Exiting\n");
        exit(0);  // Exit with status 0 (success)
    }
    else {
        // Parent
        printf("PARENT: Waiting for child %d...\n", pid);
        wait(NULL);  // Block until child terminates
        printf("PARENT: Child terminated\n\n");
    }
    
    // === Example 2: Getting exit status ===
    printf("--- Example 2: Retrieving Exit Status ---\n");
    
    pid = fork();
    
    if(pid == 0) {
        // Child exits with custom status
        printf("CHILD: Exiting with status 42\n");
        exit(42);
    }
    else {
        int status;
        wait(&status);  // Get exit status
        
        if(WIFEXITED(status)) {
            int exit_status = WEXITSTATUS(status);
            printf("PARENT: Child exited normally with status %d\n\n", exit_status);
        }
    }
    
    // === Example 3: Multiple children with wait() ===
    printf("--- Example 3: Multiple Children ---\n");
    
    int num_children = 3;
    
    // Create 3 children
    for(int i = 0; i < num_children; i++) {
        pid = fork();
        
        if(pid == 0) {
            // Child
            printf("CHILD %d: PID = %d\n", i+1, getpid());
            sleep(i + 1);  // Different sleep times
            printf("CHILD %d: Finished\n", i+1);
            exit(i + 1);  // Each child exits with different status
        }
    }
    
    // Parent waits for all children
    printf("PARENT: Waiting for all children...\n");
    
    for(int i = 0; i < num_children; i++) {
        int status;
        pid_t child_pid = wait(&status);  // Returns PID of terminated child
        
        if(WIFEXITED(status)) {
            printf("PARENT: Child %d exited with status %d\n", 
                   child_pid, WEXITSTATUS(status));
        }
    }
    
    printf("\n");
    
    // === Example 4: waitpid() for specific child ===
    printf("--- Example 4: waitpid() for Specific Child ---\n");
    
    pid_t child1 = fork();
    
    if(child1 == 0) {
        printf("CHILD 1: PID = %d, sleeping 3 seconds...\n", getpid());
        sleep(3);
        exit(1);
    }
    
    pid_t child2 = fork();
    
    if(child2 == 0) {
        printf("CHILD 2: PID = %d, sleeping 1 second...\n", getpid());
        sleep(1);
        exit(2);
    }
    
    // Wait for child2 specifically (even though child1 created first)
    printf("PARENT: Waiting specifically for child2 (%d)...\n", child2);
    
    int status;
    waitpid(child2, &status, 0);  // Wait for child2
    
    printf("PARENT: Child2 finished (exit status: %d)\n", WEXITSTATUS(status));
    printf("PARENT: Now waiting for child1...\n");
    
    waitpid(child1, &status, 0);  // Wait for child1
    
    printf("PARENT: Child1 finished (exit status: %d)\n\n", WEXITSTATUS(status));
    
    // === Example 5: Non-blocking wait (WNOHANG) ===
    printf("--- Example 5: Non-blocking waitpid() ---\n");
    
    pid = fork();
    
    if(pid == 0) {
        printf("CHILD: Sleeping 3 seconds...\n");
        sleep(3);
        exit(0);
    }
    else {
        printf("PARENT: Checking if child finished (non-blocking)...\n");
        
        // WNOHANG: return immediately if no child has exited
        for(int i = 0; i < 5; i++) {
            pid_t result = waitpid(pid, &status, WNOHANG);
            
            if(result == 0) {
                // Child still running
                printf("PARENT: Child still running... (check %d)\n", i+1);
                sleep(1);
            }
            else if(result == pid) {
                // Child terminated
                printf("PARENT: Child terminated!\n");
                break;
            }
        }
    }
    
    printf("\n");
    
    // === Example 6: Wait for all children (loop until no more) ===
    printf("--- Example 6: Wait for All Children (Generic) ---\n");
    
    // Create 5 children
    for(int i = 0; i < 5; i++) {
        if(fork() == 0) {
            printf("Child %d: PID = %d\n", i, getpid());
            sleep(1);
            exit(0);
        }
    }
    
    // Wait for all children
    int count = 0;
    while(wait(NULL) > 0) {
        count++;
    }
    
    printf("PARENT: All %d children terminated\n\n", count);
    
    printf("========== SUMMARY ==========\n");
    printf("wait() and waitpid() prevent zombie processes\n");
    printf("Always wait for children to clean up resources\n");
    
    return 0;
}

/*
Concepts Learned:
1. wait() - wait for any child process to terminate
2. waitpid() - wait for specific child process
3. Exit status - value child returns to parent
4. Zombie process - terminated but not cleaned up
5. WIFEXITED() - check if child exited normally
6. WEXITSTATUS() - get exit status value
7. WNOHANG - non-blocking wait option
8. Resource cleanup - preventing zombie processes

Key Points To Remember:
1. wait() returns:
   - PID of terminated child on success
   - -1 on error or no children

2. Without wait(), child becomes zombie:
   - Process terminated but entry remains in process table
   - Wastes system resources
   - Stays until parent calls wait()

3. wait() blocks until child terminates:
   - Parent suspended during wait
   - Resumes when any child exits

4. waitpid() is more flexible:
   - Can wait for specific child
   - Can be non-blocking (WNOHANG)
   - More control than wait()

5. Exit status macros:
   - WIFEXITED(status) - true if exited normally
   - WEXITSTATUS(status) - get exit code
   - WIFSIGNALED(status) - true if killed by signal
   - WTERMSIG(status) - get signal number

Wait Functions:
Function         | Purpose
-----------------|----------------------------------
wait(status)     | Wait for any child
waitpid(pid,     | Wait for specific child
  status, opts)  | with options

waitpid() Options:
Option      | Meaning
------------|------------------------------------------
0           | Block until child terminates
WNOHANG     | Return immediately if no child terminated
WUNTRACED   | Also return for stopped children

Status Macros:
Macro               | Returns
--------------------|----------------------------------
WIFEXITED(status)   | True if child exited normally
WEXITSTATUS(status) | Exit status (0-255)
WIFSIGNALED(status) | True if killed by signal
WTERMSIG(status)    | Signal number that killed child
WIFSTOPPED(status)  | True if child stopped
WSTOPSIG(status)    | Signal that stopped child

Common Interview Questions:
1. What is wait() used for?
   - Wait for child process to terminate
   - Get child's exit status
   - Prevent zombie processes

2. What is a zombie process?
   - Process that terminated but not cleaned up
   - Parent hasn't called wait() yet
   - Entry remains in process table

3. Difference between wait() and waitpid()?
   - wait(): waits for any child
   - waitpid(): can wait for specific child, supports options

4. What if parent doesn't call wait()?
   - Child becomes zombie
   - Resources not freed
   - Many zombies can exhaust process table

5. What if parent terminates before child?
   - Child becomes orphan
   - Adopted by init process (PID 1)
   - init will wait() for it

6. Can wait() return immediately?
   - Yes, if child already terminated
   - Or use waitpid() with WNOHANG

7. What is the range of exit status?
   - 0-255 (8 bits)
   - 0 conventionally means success
   - Non-zero means error

8. How to wait for all children?
   - Loop: while(wait(NULL) > 0);
   - Continues until no more children

Interview Tips:
- Explain zombie process clearly
- Show how wait() prevents zombies
- Demonstrate exit status retrieval
- Mention WNOHANG for non-blocking
- Discuss orphan vs zombie processes

Zombie vs Orphan:
Zombie Process:
- Child terminated, parent alive but hasn't wait()ed
- Process dead but entry remains
- Shows as <defunct> in ps command
- Wastes process table entry

Orphan Process:
- Parent terminated before child
- Child still running
- Adopted by init (PID 1)
- Not a problem (init will wait)

Exit Status:
exit(0);      // Success
exit(1);      // Error
exit(42);     // Custom code

In parent:
int status;
wait(&status);
int code = WEXITSTATUS(status);  // Get 42

Common Pitfalls:
1. Not calling wait() - creates zombies
2. Calling wait() without children - blocks forever
3. Not checking WIFEXITED() before WEXITSTATUS()
4. Ignoring wait() return value
5. Not waiting for all children

Best Practices:
1. Always wait() for children you create
2. Check return value of wait()
3. Use WIFEXITED() before WEXITSTATUS()
4. Handle signals that may interrupt wait()
5. Consider SIGCHLD handler for async notification

Real-World Usage:
1. Shell waiting for commands
2. Process supervision
3. Job control
4. Parallel processing
5. Daemon processes

Example: Checking All Exit Conditions:
int status;
pid_t pid = wait(&status);

if(pid == -1) {
    perror("wait failed");
}
else if(WIFEXITED(status)) {
    printf("Exited normally: %d\n", WEXITSTATUS(status));
}
else if(WIFSIGNALED(status)) {
    printf("Killed by signal: %d\n", WTERMSIG(status));
}
else if(WIFSTOPPED(status)) {
    printf("Stopped by signal: %d\n", WSTOPSIG(status));
}

Compilation:
gcc 03_wait_waitpid.c -o 03_wait_waitpid

Execution:
./03_wait_waitpid

Expected Output:
- Example 1: Parent waits for child to finish
- Example 2: Exit status successfully retrieved
- Example 3: All children waited in order they finish
- Example 4: Specific child waited using waitpid
- Example 5: Non-blocking checks shown
- Example 6: Generic loop waits for all children
*/
