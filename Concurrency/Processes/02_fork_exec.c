#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// ===== FORK() + EXEC() FAMILY =====
// Platform: Linux (POSIX)
// Compile: gcc 02_fork_exec.c -o 02_fork_exec
// Run: ./02_fork_exec

// exec() family replaces current process image with new program
// After successful exec(), original code does NOT continue
// Commonly used with fork() to run different programs

// exec() variants:
// execl()  - list arguments
// execv()  - vector (array) of arguments
// execle() - list + environment
// execve() - vector + environment
// execlp() - list + search PATH
// execvp() - vector + search PATH

int main() {
    printf("========== FORK + EXEC EXAMPLES ==========\n\n");
    
    // === Example 1: Simple exec with execl() ===
    printf("--- Example 1: execl() to run 'ls' ---\n");
    
    pid_t pid = fork();
    
    if(pid == 0) {
        // Child process
        printf("CHILD: Executing 'ls -l' command...\n");
        
        // execl("/bin/ls", "ls", "-l", NULL);
        // Path: /bin/ls
        // argv[0]: "ls" (program name by convention)
        // argv[1]: "-l"
        // argv[n]: NULL (terminator)
        
        execl("/bin/ls", "ls", "-l", NULL);
        
        // This line executes ONLY if exec() fails
        perror("execl failed");
        exit(1);
    }
    else {
        // Parent process
        wait(NULL);  // Wait for child
        printf("PARENT: Child finished\n\n");
    }
    
    // === Example 2: execlp() - searches PATH ===
    printf("--- Example 2: execlp() with PATH search ---\n");
    
    pid = fork();
    
    if(pid == 0) {
        printf("CHILD: Executing 'echo' command...\n");
        
        // execlp() searches for command in PATH environment variable
        execlp("echo", "echo", "Hello from exec!", NULL);
        
        perror("execlp failed");
        exit(1);
    }
    else {
        wait(NULL);
        printf("PARENT: Echo command completed\n\n");
    }
    
    // === Example 3: execv() with argument array ===
    printf("--- Example 3: execv() with argument array ---\n");
    
    pid = fork();
    
    if(pid == 0) {
        // Prepare argument array
        char *args[] = {"ls", "-a", "-l", NULL};
        
        printf("CHILD: Executing 'ls -a -l'\n");
        execv("/bin/ls", args);
        
        perror("execv failed");
        exit(1);
    }
    else {
        wait(NULL);
        printf("PARENT: ls completed\n\n");
    }
    
    // === Example 4: Running another program ===
    printf("--- Example 4: Execute /bin/date ---\n");
    
    pid = fork();
    
    if(pid == 0) {
        printf("CHILD: Current date and time:\n");
        execl("/bin/date", "date", NULL);
        
        perror("execl failed");
        exit(1);
    }
    else {
        wait(NULL);
        printf("PARENT: Date command completed\n\n");
    }
    
    // === Example 5: Execute with different working directory ===
    printf("--- Example 5: Run command in different directory ---\n");
    
    pid = fork();
    
    if(pid == 0) {
        // Change directory before exec
        if(chdir("/tmp") == 0) {
            printf("CHILD: Changed to /tmp directory\n");
            printf("CHILD: Current working directory:\n");
            execlp("pwd", "pwd", NULL);
        }
        else {
            perror("chdir failed");
        }
        
        exit(1);
    }
    else {
        wait(NULL);
        printf("PARENT: pwd command completed\n\n");
    }
    
    // === Example 6: exec failure handling ===
    printf("--- Example 6: Handling exec failure ---\n");
    
    pid = fork();
    
    if(pid == 0) {
        printf("CHILD: Trying to execute non-existent command...\n");
        
        execl("/bin/nonexistent", "nonexistent", NULL);
        
        // This executes because exec failed
        perror("CHILD: exec failed as expected");
        printf("CHILD: Continuing after failed exec\n");
        exit(1);
    }
    else {
        int status;
        wait(&status);
        
        if(WIFEXITED(status)) {
            printf("PARENT: Child exited with code %d\n", WEXITSTATUS(status));
        }
    }
    
    printf("\n========== SUMMARY ==========\n");
    printf("All fork+exec examples completed\n");
    
    return 0;
}

/*
Concepts Learned:
1. exec() family - replace process image with new program
2. fork() + exec() - standard way to run new program
3. execl() - arguments as list
4. execlp() - searches PATH environment variable
5. execv() - arguments as array
6. exec() doesn't return on success (process replaced)
7. exec() returns only on error
8. Child inherits: file descriptors, environment, working directory

Key Points To Remember:
1. exec() REPLACES current process:
   - New code loaded
   - Data, stack reset
   - PID remains same
   - Open files remain (unless FD_CLOEXEC set)

2. exec() + fork() pattern:
   - fork() creates child
   - child calls exec() to run different program
   - parent continues original program

3. After successful exec(), code after exec() NEVER runs

4. exec() returns ONLY on error (returns -1)

5. Always check for exec() failure

6. Use execlp() or execvp() for commands in PATH

Exec Family:
Function    | Arguments        | PATH search | Environment
------------|------------------|-------------|-------------
execl()     | List             | No          | Inherited
execv()     | Vector (array)   | No          | Inherited
execle()    | List             | No          | Provided
execve()    | Vector           | No          | Provided
execlp()    | List             | Yes         | Inherited
execvp()    | Vector           | Yes         | Inherited

Syntax Examples:
execl("/bin/ls", "ls", "-l", NULL);
       ^            ^     ^     ^
       path         argv[0] argv[1] terminator

execlp("ls", "ls", "-l", NULL);
       ^      ^     ^     ^
       cmd   argv[0] argv[1] terminator
       (searches PATH)

char *args[] = {"ls", "-l", NULL};
execv("/bin/ls", args);

What Exec Preserves:
- Process ID (PID)
- Parent Process ID (PPID)
- Real user/group ID
- Open file descriptors (unless FD_CLOEXEC)
- Current working directory
- Signal dispositions (some)
- Resource limits

What Exec Replaces:
- Code (text segment)
- Data segment
- Stack
- Heap
- Program name

Common Interview Questions:
1. What does exec() do?
   - Replaces current process image with new program

2. Why use fork() before exec()?
   - To run new program without replacing parent
   - Standard way to launch processes

3. What happens after successful exec()?
   - Process transformed into new program
   - Original code doesn't continue

4. When does exec() return?
   - ONLY on error (returns -1)
   - Never returns on success

5. Difference between execl() and execv()?
   - execl(): arguments as separate parameters
   - execv(): arguments as array

6. When to use execlp() vs execl()?
   - execlp(): command in PATH (e.g., "ls")
   - execl(): need full path (e.g., "/bin/ls")

7. What does child inherit from parent?
   - Open files, environment, working directory, PID stays same after exec

8. How does shell execute commands?
   - fork() to create child, child calls exec() with command

Interview Tips:
- Explain fork+exec pattern clearly
- Show why we need both (fork for new process, exec for new program)
- Mention that exec doesn't return on success
- Discuss what's preserved vs replaced
- Give shell example

Fork + Exec Pattern (Shell):
// User types: ls -l

fork();          // Create child process
if(child) {
    exec("ls", "ls", "-l", NULL);  // Replace with ls
}
else {
    wait();      // Parent (shell) waits
}
// Shell continues after child exits

Common Pitfalls:
1. Forgetting NULL terminator in argument list
2. Not checking exec() return value
3. Using wrong exec variant for use case
4. Assuming code after exec() runs
5. Not handling file descriptor inheritance properly

Best Practices:
1. Always check exec() return value (means failure)
2. Use execlp/execvp for PATH commands
3. Close unneeded file descriptors before exec
4. Handle exec failures gracefully
5. Use execv for dynamic argument lists

Real-World Usage:
1. Shell command execution
2. System calls (system() uses fork+exec)
3. Daemon processes
4. CGI scripts
5. Process spawning in servers

Why Fork + Exec?
Q: Why not just exec() in parent?
A: Parent process would be replaced!

Q: Why not just fork()?
A: Child would run same code as parent

Q: Why both together?
A: Create new process (fork) running different program (exec)

Error Handling:
if(fork() == 0) {
    // Child
    execl("/bin/cmd", "cmd", NULL);
    
    // Only reached if exec fails
    perror("exec failed");
    exit(1);  // Important: exit child!
}

Compilation:
gcc 02_fork_exec.c -o 02_fork_exec

Execution:
./02_fork_exec

Expected Output:
- Example 1: Lists files with 'ls -l'
- Example 2: Echoes message
- Example 3: Lists all files including hidden
- Example 4: Shows current date/time
- Example 5: Shows /tmp directory path
- Example 6: Shows error for non-existent command
*/
