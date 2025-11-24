#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// ===== ZOMBIE AND ORPHAN PROCESSES =====
// Platform: Linux (POSIX)
// Compile: gcc 06_zombie_orphan.c -o 06_zombie_orphan
// Run: ./06_zombie_orphan

// Zombie: Child terminated but parent hasn't called wait()
// Orphan: Parent terminated before child

void demonstrate_zombie() {
    printf("========== ZOMBIE PROCESS DEMONSTRATION ==========\n\n");
    
    printf("Creating zombie process...\n");
    
    pid_t pid = fork();
    
    if(pid == 0) {
        // Child process
        printf("CHILD: PID = %d\n", getpid());
        printf("CHILD: Terminating now...\n");
        exit(0);  // Child exits
        
        // Child is now zombie (terminated but not reaped)
    }
    else {
        // Parent process
        printf("PARENT: Child PID = %d\n", pid);
        printf("PARENT: NOT calling wait() - child becomes zombie\n");
        printf("PARENT: Check 'ps aux | grep defunct' or 'ps aux | grep Z'\n");
        printf("PARENT: Child will appear as <defunct> or with 'Z' status\n");
        printf("PARENT: Sleeping for 10 seconds...\n\n");
        
        // Parent does NOT call wait()
        // Child becomes zombie for 10 seconds
        sleep(10);
        
        printf("PARENT: Now calling wait() to reap zombie...\n");
        wait(NULL);  // Reap zombie child
        
        printf("PARENT: Zombie reaped successfully\n");
        printf("PARENT: Check 'ps' again - zombie should be gone\n\n");
    }
}

void demonstrate_orphan() {
    printf("========== ORPHAN PROCESS DEMONSTRATION ==========\n\n");
    
    printf("Creating orphan process...\n");
    
    pid_t pid = fork();
    
    if(pid == 0) {
        // Child process
        printf("CHILD: PID = %d, Parent PID = %d\n", getpid(), getppid());
        printf("CHILD: Sleeping for 5 seconds...\n");
        
        sleep(5);
        
        // After parent terminates, child becomes orphan
        // Adopted by init (PID 1) or systemd
        printf("CHILD: Woke up! Parent PID now = %d\n", getppid());
        
        if(getppid() == 1) {
            printf("CHILD: I'm an orphan! Adopted by init (PID 1)\n");
        }
        else {
            printf("CHILD: I'm an orphan! Adopted by PID %d (systemd)\n", getppid());
        }
        
        printf("CHILD: Exiting now\n");
        exit(0);
    }
    else {
        // Parent process
        printf("PARENT: PID = %d, Child PID = %d\n", getpid(), pid);
        printf("PARENT: Terminating immediately (before child)...\n");
        printf("PARENT: Child will become orphan\n\n");
        
        // Parent exits before child
        exit(0);
    }
}

void demonstrate_zombie_prevention() {
    printf("========== PREVENTING ZOMBIES ==========\n\n");
    
    printf("--- Method 1: wait() in parent ---\n");
    
    pid_t pid = fork();
    
    if(pid == 0) {
        printf("CHILD: Doing work...\n");
        sleep(2);
        printf("CHILD: Exiting\n");
        exit(0);
    }
    else {
        printf("PARENT: Waiting for child...\n");
        wait(NULL);  // Immediately reap child
        printf("PARENT: Child reaped - no zombie!\n\n");
    }
    
    printf("--- Method 2: SIGCHLD handler ---\n");
    
    // Signal handler to reap children
    void sigchld_handler(int signum) {
        // Reap all terminated children
        while(waitpid(-1, NULL, WNOHANG) > 0);
        printf("[HANDLER] Child reaped asynchronously\n");
    }
    
    signal(SIGCHLD, sigchld_handler);
    
    pid = fork();
    
    if(pid == 0) {
        printf("CHILD: Working...\n");
        sleep(2);
        printf("CHILD: Exiting\n");
        exit(0);
    }
    else {
        printf("PARENT: Continuing work, SIGCHLD handler will reap child\n");
        sleep(3);  // Do other work
        printf("PARENT: Done\n\n");
    }
    
    signal(SIGCHLD, SIG_DFL);  // Reset handler
    
    printf("--- Method 3: Double fork (daemon) ---\n");
    
    pid = fork();
    
    if(pid == 0) {
        // First child
        printf("FIRST CHILD: Creating second child...\n");
        
        pid_t pid2 = fork();
        
        if(pid2 == 0) {
            // Second child (grandchild)
            printf("SECOND CHILD: I will become orphan and adopted by init\n");
            printf("SECOND CHILD: No zombie because init will wait() for me\n");
            sleep(2);
            printf("SECOND CHILD: Exiting\n");
            exit(0);
        }
        else {
            // First child exits immediately
            printf("FIRST CHILD: Exiting immediately\n");
            exit(0);
        }
    }
    else {
        // Original parent
        printf("PARENT: Waiting for first child only\n");
        wait(NULL);  // Wait for first child
        printf("PARENT: First child reaped\n");
        printf("PARENT: Second child is now orphan (adopted by init)\n");
        sleep(3);
        printf("PARENT: No zombies! init handles second child\n\n");
    }
}

void demonstrate_multiple_zombies() {
    printf("========== MULTIPLE ZOMBIES ==========\n\n");
    
    printf("Creating 5 zombie processes...\n");
    
    for(int i = 0; i < 5; i++) {
        pid_t pid = fork();
        
        if(pid == 0) {
            printf("Child %d: PID = %d, exiting\n", i+1, getpid());
            exit(0);
        }
    }
    
    // Parent doesn't wait - all 5 children become zombies
    printf("\nPARENT: Created 5 children, not waiting\n");
    printf("PARENT: All 5 are now zombies\n");
    printf("PARENT: Check 'ps aux | grep defunct'\n");
    printf("PARENT: Sleeping 5 seconds...\n\n");
    
    sleep(5);
    
    printf("PARENT: Now reaping all zombies...\n");
    
    int count = 0;
    while(wait(NULL) > 0) {
        count++;
    }
    
    printf("PARENT: Reaped %d zombie processes\n\n", count);
}

int main() {
    int choice;
    
    printf("========== ZOMBIE AND ORPHAN PROCESSES ==========\n\n");
    printf("Select demonstration:\n");
    printf("1. Zombie Process\n");
    printf("2. Orphan Process\n");
    printf("3. Zombie Prevention Methods\n");
    printf("4. Multiple Zombies\n");
    printf("5. All Examples\n");
    printf("\nEnter choice (1-5): ");
    
    scanf("%d", &choice);
    printf("\n");
    
    switch(choice) {
        case 1:
            demonstrate_zombie();
            break;
        case 2:
            demonstrate_orphan();
            break;
        case 3:
            demonstrate_zombie_prevention();
            break;
        case 4:
            demonstrate_multiple_zombies();
            break;
        case 5:
            demonstrate_zombie();
            sleep(2);
            demonstrate_orphan();
            sleep(2);
            demonstrate_zombie_prevention();
            sleep(2);
            demonstrate_multiple_zombies();
            break;
        default:
            printf("Invalid choice\n");
    }
    
    printf("========== DEMONSTRATION COMPLETE ==========\n");
    
    return 0;
}

/*
Concepts Learned:
1. Zombie Process - terminated but not reaped
2. Orphan Process - parent terminated before child
3. Process reaping - calling wait() to clean up
4. init/systemd adoption - adopts orphan processes
5. SIGCHLD handler - async child cleanup
6. Double fork technique - daemon creation
7. Process table - where zombie entries remain
8. <defunct> - ps status for zombie processes

Key Points To Remember:
1. Zombie Process:
   - Child has terminated (exit() called)
   - Parent hasn't called wait() yet
   - Process entry remains in process table
   - Marked as <defunct> in ps output
   - Status shows 'Z'
   - No CPU/memory used but wastes PID

2. Orphan Process:
   - Parent terminated before child
   - Child still running
   - Automatically adopted by init (PID 1) or systemd
   - NOT a problem (init will wait() for it)
   - Normal process, just has new parent

3. Preventing Zombies:
   - Call wait() or waitpid() in parent
   - Install SIGCHLD handler with wait()
   - Use double fork (daemon technique)
   - Set SIGCHLD to SIG_IGN (not recommended)

4. Zombie is NOT:
   - Running process (it's terminated)
   - Using resources (only process table entry)
   - Same as orphan (different concepts)

Process States:
State    | Description                  | ps Status
---------|------------------------------|------------
Running  | Executing or runnable        | R
Sleeping | Waiting for event            | S
Stopped  | Stopped by signal            | T
Zombie   | Terminated, not reaped       | Z
Orphan   | Parent died, adopted by init | (normal state)

Zombie vs Orphan:
Property         | Zombie              | Orphan
-----------------|---------------------|------------------
Status           | Terminated          | Running
Parent           | Alive, didn't wait()| Terminated
Problem?         | Yes (wastes PID)    | No (init adopts)
Solution         | Parent call wait()  | None needed
ps status        | Z (defunct)         | Normal

Common Interview Questions:
1. What is a zombie process?
   - Terminated child whose parent hasn't called wait()
   - Entry remains in process table

2. What is an orphan process?
   - Process whose parent terminated before it
   - Adopted by init (PID 1)

3. How to prevent zombie processes?
   - Parent calls wait() or waitpid()
   - Install SIGCHLD handler
   - Use double fork technique

4. Are zombie processes dangerous?
   - Waste process table entries
   - Can exhaust available PIDs
   - No CPU/memory usage

5. What happens to orphan processes?
   - Adopted by init or systemd
   - Continue running normally
   - init will reap them when they exit

6. Can zombies be killed?
   - NO! Already dead
   - Only parent's wait() removes them
   - If parent dead, zombie disappears

7. How to find zombie processes?
   - ps aux | grep defunct
   - ps aux | grep Z
   - top (look for Z state)

8. What is double fork technique?
   - Parent forks child
   - Child forks grandchild and exits
   - Grandchild orphaned, adopted by init
   - No zombies (init reaps grandchild)

Interview Tips:
- Clearly differentiate zombie vs orphan
- Explain why zombies are problematic
- Show prevention techniques
- Mention init/systemd adoption
- Discuss real-world scenarios

Identifying Processes:
# Find zombies
ps aux | grep Z
ps aux | grep defunct

# See parent-child relationship
ps -ef | grep process_name
pstree -p

# Count zombies
ps aux | awk '$8 == "Z" {count++} END {print count}'

Prevention Methods Comparison:
Method              | Pros                    | Cons
--------------------|-------------------------|------------------
wait() in parent    | Simple, reliable        | Parent blocks
SIGCHLD handler     | Asynchronous            | More complex
Double fork         | Clean daemon creation   | Extra process
SIG_IGN on SIGCHLD  | No handler needed       | Lose exit status

Common Pitfalls:
1. Creating processes without waiting
2. Parent loops without reaping children
3. Confusing zombie with orphan
4. Trying to kill zombie (can't kill what's dead!)
5. Not handling SIGCHLD in long-running programs

Best Practices:
1. Always wait() for children you create
2. Use SIGCHLD handler in daemons/servers
3. Use waitpid(-1, NULL, WNOHANG) to reap all
4. Monitor for zombie accumulation
5. Use double fork for daemons

Real-World Scenarios:
1. Web server forking workers - must reap children
2. Shell executing commands - waits for each
3. Daemon processes - use double fork
4. Long-running services - SIGCHLD handler
5. Process pools - careful child management

Zombie Bomb (Don't do this!):
while(1) {
    if(fork() == 0) exit(0);  // Create zombies rapidly
    // Parent doesn't wait - system runs out of PIDs!
}

Proper Pattern:
while(have_work()) {
    pid_t pid = fork();
    if(pid == 0) {
        do_work();
        exit(0);
    }
    // Reap completed children
    while(waitpid(-1, NULL, WNOHANG) > 0);
}

Compilation:
gcc 06_zombie_orphan.c -o 06_zombie_orphan

Execution:
./06_zombie_orphan

During execution, in another terminal:
ps aux | grep defunct    # See zombies
ps -ef | grep <pid>      # See parent-child relationship
pstree -p <pid>          # Process tree

Expected Output:
- Option 1: Creates zombie, shows in ps, then reaps it
- Option 2: Creates orphan, shows adoption by init
- Option 3: Demonstrates all prevention methods
- Option 4: Creates and reaps multiple zombies
- Option 5: Runs all demonstrations

Testing:
1. Run the program
2. In another terminal: ps aux | grep your_username
3. Look for 'Z' status or '<defunct>'
4. Observe zombie disappear after parent calls wait()
*/
