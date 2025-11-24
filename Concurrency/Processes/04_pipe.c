#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

// ===== PIPES FOR INTER-PROCESS COMMUNICATION (IPC) =====
// Platform: Linux (POSIX)
// Compile: gcc 04_pipe.c -o 04_pipe
// Run: ./04_pipe

// Pipe is unidirectional communication channel
// Data written to write end (fd[1]) can be read from read end (fd[0])
// Commonly used between parent and child processes

int main() {
    printf("========== PIPE EXAMPLES ==========\n\n");
    
    // === Example 1: Basic pipe usage ===
    printf("--- Example 1: Basic Pipe (Parent writes, Child reads) ---\n");
    
    int pipefd[2];  // pipefd[0] = read end, pipefd[1] = write end
    char buffer[100];
    
    // Create pipe
    if(pipe(pipefd) == -1) {
        perror("pipe failed");
        exit(1);
    }
    
    pid_t pid = fork();
    
    if(pid == 0) {
        // Child process - Reader
        close(pipefd[1]);  // Close unused write end
        
        printf("CHILD: Waiting to read from pipe...\n");
        
        // Read from pipe
        ssize_t bytes_read = read(pipefd[0], buffer, sizeof(buffer));
        buffer[bytes_read] = '\0';  // Null terminate
        
        printf("CHILD: Received: '%s'\n", buffer);
        
        close(pipefd[0]);  // Close read end
        exit(0);
    }
    else {
        // Parent process - Writer
        close(pipefd[0]);  // Close unused read end
        
        char message[] = "Hello from parent process!";
        printf("PARENT: Writing to pipe: '%s'\n", message);
        
        // Write to pipe
        write(pipefd[1], message, strlen(message));
        
        close(pipefd[1]);  // Close write end
        wait(NULL);  // Wait for child
        printf("PARENT: Child finished reading\n\n");
    }
    
    // === Example 2: Bidirectional communication (two pipes) ===
    printf("--- Example 2: Bidirectional Communication ---\n");
    
    int pipe1[2], pipe2[2];  // pipe1: parent->child, pipe2: child->parent
    
    if(pipe(pipe1) == -1 || pipe(pipe2) == -1) {
        perror("pipe failed");
        exit(1);
    }
    
    pid = fork();
    
    if(pid == 0) {
        // Child process
        close(pipe1[1]);  // Close write end of pipe1
        close(pipe2[0]);  // Close read end of pipe2
        
        // Read from parent
        char recv_buf[100];
        read(pipe1[0], recv_buf, sizeof(recv_buf));
        printf("CHILD: Received from parent: '%s'\n", recv_buf);
        
        // Send response to parent
        char response[] = "Message received, thanks!";
        write(pipe2[1], response, strlen(response));
        printf("CHILD: Sent response to parent\n");
        
        close(pipe1[0]);
        close(pipe2[1]);
        exit(0);
    }
    else {
        // Parent process
        close(pipe1[0]);  // Close read end of pipe1
        close(pipe2[1]);  // Close write end of pipe2
        
        // Send to child
        char msg[] = "Hello child, how are you?";
        write(pipe1[1], msg, strlen(msg));
        printf("PARENT: Sent to child: '%s'\n", msg);
        
        // Read response from child
        char resp_buf[100];
        ssize_t n = read(pipe2[0], resp_buf, sizeof(resp_buf));
        resp_buf[n] = '\0';
        printf("PARENT: Received response: '%s'\n", resp_buf);
        
        close(pipe1[1]);
        close(pipe2[0]);
        wait(NULL);
        printf("\n");
    }
    
    // === Example 3: Pipe with multiple children ===
    printf("--- Example 3: Parent sends to Multiple Children ---\n");
    
    int pipe_multi[2];
    pipe(pipe_multi);
    
    int num_children = 3;
    
    for(int i = 0; i < num_children; i++) {
        if(fork() == 0) {
            // Child
            close(pipe_multi[1]);  // Close write end
            
            int number;
            read(pipe_multi[0], &number, sizeof(int));
            
            printf("Child %d: Received number %d, square = %d\n", 
                   i+1, number, number*number);
            
            close(pipe_multi[0]);
            exit(0);
        }
    }
    
    // Parent
    close(pipe_multi[0]);  // Close read end
    
    for(int i = 1; i <= num_children; i++) {
        printf("PARENT: Sending %d to children\n", i*10);
        int num = i * 10;
        write(pipe_multi[1], &num, sizeof(int));
    }
    
    close(pipe_multi[1]);
    
    // Wait for all children
    while(wait(NULL) > 0);
    
    printf("\n");
    
    // === Example 4: Pipe to simulate shell pipeline (ls | wc) ===
    printf("--- Example 4: Simulating Shell Pipeline (ls | wc -l) ---\n");
    
    int pipeline[2];
    pipe(pipeline);
    
    pid = fork();
    
    if(pid == 0) {
        // First child: runs 'ls'
        close(pipeline[0]);  // Close read end
        
        // Redirect stdout to pipe write end
        dup2(pipeline[1], STDOUT_FILENO);
        close(pipeline[1]);
        
        // Execute ls
        execlp("ls", "ls", NULL);
        perror("execlp ls failed");
        exit(1);
    }
    else {
        // Parent forks again for 'wc'
        pid_t pid2 = fork();
        
        if(pid2 == 0) {
            // Second child: runs 'wc -l'
            close(pipeline[1]);  // Close write end
            
            // Redirect stdin to pipe read end
            dup2(pipeline[0], STDIN_FILENO);
            close(pipeline[0]);
            
            // Execute wc
            execlp("wc", "wc", "-l", NULL);
            perror("execlp wc failed");
            exit(1);
        }
        else {
            // Parent closes both ends
            close(pipeline[0]);
            close(pipeline[1]);
            
            // Wait for both children
            wait(NULL);
            wait(NULL);
            
            printf("PARENT: Pipeline completed\n\n");
        }
    }
    
    // === Example 5: Named values communication ===
    printf("--- Example 5: Sending Struct Through Pipe ---\n");
    
    typedef struct {
        int id;
        char name[50];
        float value;
    } Data;
    
    int data_pipe[2];
    pipe(data_pipe);
    
    pid = fork();
    
    if(pid == 0) {
        // Child - receiver
        close(data_pipe[1]);
        
        Data received;
        read(data_pipe[0], &received, sizeof(Data));
        
        printf("CHILD: Received struct:\n");
        printf("  ID: %d\n", received.id);
        printf("  Name: %s\n", received.name);
        printf("  Value: %.2f\n", received.value);
        
        close(data_pipe[0]);
        exit(0);
    }
    else {
        // Parent - sender
        close(data_pipe[0]);
        
        Data send_data = {101, "Test Data", 99.99};
        
        printf("PARENT: Sending struct through pipe\n");
        write(data_pipe[1], &send_data, sizeof(Data));
        
        close(data_pipe[1]);
        wait(NULL);
    }
    
    printf("\n========== SUMMARY ==========\n");
    printf("Pipes provide unidirectional IPC between processes\n");
    printf("Commonly used with fork() for parent-child communication\n");
    
    return 0;
}

/*
Concepts Learned:
1. Pipe - unidirectional data channel
2. pipe() system call - creates pipe with two file descriptors
3. fd[0] - read end of pipe
4. fd[1] - write end of pipe
5. Pipes work between related processes (parent-child)
6. dup2() - redirect stdin/stdout to pipe
7. Close unused pipe ends to avoid blocking
8. Pipes have limited buffer size (usually 64KB on Linux)

Key Points To Remember:
1. Pipe creation:
   int pipefd[2];
   pipe(pipefd);
   // pipefd[0] = read end
   // pipefd[1] = write end

2. Pipe is unidirectional:
   - Data flows one way only
   - Need two pipes for bidirectional communication

3. Close unused ends:
   - Reader closes write end
   - Writer closes read end
   - Important to avoid blocking

4. Blocking behavior:
   - read() blocks if pipe empty
   - write() blocks if pipe full
   - read() returns 0 when all write ends closed

5. Pipe buffer is finite:
   - Usually 64KB on Linux
   - Large writes may block

Pipe System Calls:
Function         | Purpose
-----------------|----------------------------------
pipe(pipefd)     | Create pipe, returns two FDs
read(fd, buf, n) | Read from pipe (blocking)
write(fd, buf, n)| Write to pipe (blocking)
close(fd)        | Close pipe end
dup2(old, new)   | Duplicate file descriptor

Pipe Characteristics:
Property         | Value
-----------------|----------------------------------
Direction        | Unidirectional
Buffer size      | ~64KB (PIPE_BUF)
Atomic writes    | Up to PIPE_BUF bytes
Between          | Related processes only
File descriptor  | Yes (can use read/write)

Common Interview Questions:
1. What is a pipe?
   - Unidirectional IPC mechanism using file descriptors

2. How does pipe() work?
   - Creates two file descriptors: read end and write end
   - Data written to fd[1] can be read from fd[0]

3. Why close unused pipe ends?
   - Prevents blocking
   - Reader won't get EOF if write end open
   - Writer blocks if no reader

4. Can pipes work between unrelated processes?
   - No, only related processes (parent-child)
   - Use named pipes (FIFOs) for unrelated processes

5. What happens if you write to pipe with no reader?
   - SIGPIPE signal sent to writer
   - Writer terminates if signal not handled

6. How to implement bidirectional communication?
   - Use two pipes (one for each direction)

7. How do shell pipelines work? (ls | wc)
   - Parent forks two children
   - First child redirects stdout to pipe
   - Second child redirects stdin from pipe

8. What is pipe buffer size?
   - Typically 64KB on Linux (PIPE_BUF)
   - Can check with ulimit -p or fpathconf()

Interview Tips:
- Draw diagram showing pipe data flow
- Explain fork() + pipe() pattern
- Show how shell pipelines work
- Mention named pipes (FIFOs) for unrelated processes
- Discuss blocking behavior
- Compare with other IPC mechanisms

Pipe Usage Pattern:
1. Create pipe before fork
2. Fork process
3. Child closes unused end
4. Parent closes unused end
5. Communicate through pipe
6. Close pipe ends when done

Shell Pipeline Simulation:
// command1 | command2

pipe(pipefd);

if(fork() == 0) {
    // Child 1: command1
    dup2(pipefd[1], STDOUT_FILENO);  // Redirect stdout
    close(pipefd[0]);
    close(pipefd[1]);
    exec("command1");
}

if(fork() == 0) {
    // Child 2: command2
    dup2(pipefd[0], STDIN_FILENO);   // Redirect stdin
    close(pipefd[0]);
    close(pipefd[1]);
    exec("command2");
}

close(pipefd[0]);
close(pipefd[1]);

Common Pitfalls:
1. Not closing unused pipe ends (deadlock)
2. Closing pipe ends before reading/writing complete
3. Assuming pipe is bidirectional
4. Not handling SIGPIPE
5. Ignoring pipe buffer size limits

Best Practices:
1. Close unused ends immediately after fork
2. Check return values of pipe(), read(), write()
3. Use proper buffer sizes
4. Handle SIGPIPE signal
5. Close pipes when communication complete

Pipe vs Other IPC:
Mechanism        | Use Case
-----------------|----------------------------------
Pipe             | Parent-child, temporary
Named Pipe(FIFO) | Unrelated processes
Message Queue    | Multiple processes, priority
Shared Memory    | High performance, large data
Socket           | Network communication

Real-World Usage:
1. Shell command pipelines
2. Process communication in servers
3. Producer-consumer patterns
4. Data streaming
5. Filter chains

Compilation:
gcc 04_pipe.c -o 04_pipe

Execution:
./04_pipe

Expected Output:
- Example 1: Parent sends message to child through pipe
- Example 2: Bidirectional communication using two pipes
- Example 3: Parent broadcasts to multiple children
- Example 4: Shell pipeline simulation (ls | wc -l)
- Example 5: Struct passed through pipe successfully
*/
