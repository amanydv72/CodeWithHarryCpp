# Processes (POSIX Process Management)

This folder contains comprehensive examples of process creation, management, and inter-process communication (IPC) in C for Linux.

## Files Included

### 01_fork_basic.c
**Process Creation with fork()**
- `fork()` system call basics
- Parent and child processes
- Process ID (PID) and Parent PID
- Memory separation (Copy-on-Write)
- Multiple forks and process trees

**Compile:** `gcc 01_fork_basic.c -o 01_fork_basic`

### 02_fork_exec.c
**Fork + Exec Pattern**
- `exec()` family of functions
- `execl()`, `execlp()`, `execv()`, `execvp()`
- Running different programs
- Shell command execution pattern
- Error handling with exec

**Compile:** `gcc 02_fork_exec.c -o 02_fork_exec`

### 03_wait_waitpid.c
**Waiting for Child Processes**
- `wait()` - wait for any child
- `waitpid()` - wait for specific child
- Exit status retrieval
- Preventing zombie processes
- Non-blocking wait (WNOHANG)

**Compile:** `gcc 03_wait_waitpid.c -o 03_wait_waitpid`

### 04_pipe.c
**Inter-Process Communication with Pipes**
- `pipe()` system call
- Unidirectional communication
- Parent-child communication
- Bidirectional pipes (two pipes)
- Shell pipeline simulation (ls | wc)

**Compile:** `gcc 04_pipe.c -o 04_pipe`

### 05_signals.c
**Signal Handling**
- `signal()` - register handlers
- `kill()` - send signals
- Common signals (SIGINT, SIGTERM, SIGUSR1)
- `alarm()` - timer signals
- Asynchronous notification

**Compile:** `gcc 05_signals.c -o 05_signals`

### 06_zombie_orphan.c
**Zombie and Orphan Processes**
- Zombie process demonstration
- Orphan process demonstration
- Prevention techniques
- SIGCHLD handler
- Double fork technique

**Compile:** `gcc 06_zombie_orphan.c -o 06_zombie_orphan`

## Compilation Instructions

Process examples compile without special flags:

```bash
gcc filename.c -o output_name
```

## Running the Programs

```bash
./01_fork_basic
./02_fork_exec
./03_wait_waitpid
./04_pipe
./05_signals
./06_zombie_orphan
```

## Key Concepts

### Process Creation
- `fork()` creates child process
- Child gets copy of parent's memory
- Both processes run concurrently
- Returns twice: 0 in child, child PID in parent

### Process Execution
- `exec()` replaces process image
- Never returns on success
- Used with `fork()` to run different programs
- How shells execute commands

### Process Synchronization
- `wait()` prevents zombie processes
- Blocks until child terminates
- Retrieves exit status
- Essential for proper cleanup

### Inter-Process Communication
| Method   | Direction      | Use Case                    |
|----------|----------------|-----------------------------|
| Pipe     | Unidirectional | Parent-child data transfer  |
| Signal   | Notification   | Event notification          |
| FIFO     | Bidirectional  | Unrelated processes         |
| Shmem    | Shared memory  | High-performance IPC        |

## Important System Calls

### Process Management
```c
fork()          // Create child process
exec()          // Replace process image
wait()          // Wait for child termination
exit()          // Terminate process
getpid()        // Get process ID
getppid()       // Get parent process ID
```

### IPC
```c
pipe()          // Create pipe
kill()          // Send signal
signal()        // Register signal handler
alarm()         // Set timer
```

## Common Interview Topics

1. **What does fork() return?**
   - Child: 0
   - Parent: child's PID
   - Error: -1

2. **How many processes created by n forks?**
   - 2^n total processes

3. **What is a zombie process?**
   - Terminated child whose parent hasn't called wait()
   - Wastes process table entry

4. **What is an orphan process?**
   - Process whose parent terminated
   - Adopted by init (PID 1)

5. **Difference between fork() and exec()?**
   - fork(): creates new process (same program)
   - exec(): replaces process with new program

6. **How do pipes work?**
   - Unidirectional data channel
   - Data written to fd[1], read from fd[0]

7. **Which signals cannot be caught?**
   - SIGKILL (9) and SIGSTOP (19)

8. **SIGTERM vs SIGKILL?**
   - SIGTERM: can be caught, graceful shutdown
   - SIGKILL: cannot be caught, immediate kill

## Zombie vs Orphan

| Property       | Zombie                    | Orphan                     |
|----------------|---------------------------|----------------------------|
| Status         | Terminated                | Running                    |
| Parent         | Alive (didn't wait)       | Terminated                 |
| Problem?       | Yes (wastes PID)          | No (init adopts)           |
| Solution       | Parent calls wait()       | None needed                |
| ps status      | Z (defunct)               | Normal                     |

## Common Signals

| Signal   | Number | Default Action | Can Catch? | Trigger       |
|----------|--------|----------------|------------|---------------|
| SIGINT   | 2      | Terminate      | Yes        | Ctrl+C        |
| SIGQUIT  | 3      | Core dump      | Yes        | Ctrl+\        |
| SIGKILL  | 9      | Terminate      | NO         | kill -9       |
| SIGSEGV  | 11     | Core dump      | Yes        | Segfault      |
| SIGTERM  | 15     | Terminate      | Yes        | kill (default)|
| SIGCHLD  | 17     | Ignore         | Yes        | Child exit    |

## Best Practices

1. **Always call wait()** for children you create
2. **Check return values** of fork(), exec(), wait()
3. **Close unused pipe ends** to avoid blocking
4. **Handle signals properly** - use async-safe functions
5. **Avoid fork bombs** - limit process creation
6. **Clean up resources** - close files, free memory

## Debugging Process Issues

```bash
# View all processes
ps aux

# Find zombies
ps aux | grep defunct
ps aux | grep Z

# Process tree
pstree -p

# View specific process
ps -p <PID> -o pid,ppid,stat,cmd

# Send signal
kill -SIGNAL <PID>
kill -15 <PID>   # SIGTERM
kill -9 <PID>    # SIGKILL

# Monitor in real-time
top
htop
```

## Platform Requirements

- **OS:** Linux (POSIX-compliant)
- **Compiler:** gcc
- **System:** fork(), exec(), wait() are POSIX system calls

**Note:** These examples are Linux-specific and won't work on Windows. Use WSL (Windows Subsystem for Linux) or a Linux VM.

## Learning Path

1. `01_fork_basic.c` - understand process creation
2. `02_fork_exec.c` - learn fork+exec pattern
3. `03_wait_waitpid.c` - prevent zombies
4. `04_pipe.c` - IPC basics
5. `05_signals.c` - asynchronous notifications
6. `06_zombie_orphan.c` - common pitfalls

## Common Errors and Solutions

### 1. Zombie Processes
```
Problem: Child becomes <defunct>
Solution: Parent must call wait()
```

### 2. Pipe Blocking
```
Problem: read() or write() hangs
Solution: Close unused pipe ends
```

### 3. exec() Returns
```
Problem: Code after exec() runs
Solution: exec() failed - check errno
```

### 4. Fork Bomb
```
Problem: System becomes unresponsive
Solution: Limit with ulimit -u
```

## Real-World Applications

1. **Shell** - fork+exec for each command
2. **Web Servers** - fork per request (older model)
3. **Daemons** - background processes
4. **Process Pools** - pre-forked workers
5. **Job Control** - process groups, signals

## Interview Preparation Checklist

- [ ] Explain fork() return values
- [ ] Calculate processes from multiple forks
- [ ] Differentiate zombie vs orphan
- [ ] Demonstrate fork+exec+wait pattern
- [ ] Create pipe for parent-child communication
- [ ] Handle common signals (SIGINT, SIGTERM)
- [ ] Prevent zombie processes
- [ ] Understand when to use processes vs threads

## Additional Resources

- `man fork`
- `man exec`
- `man wait`
- `man pipe`
- `man signal`
- Advanced Programming in the UNIX Environment (APUE)

## Testing Your Programs

```bash
# Run program in background
./program &

# Check if zombies created
ps aux | grep defunct

# Send signals for testing
kill -USR1 <PID>
kill -INT <PID>
kill -TERM <PID>

# Monitor children
watch -n 1 'ps -ef | grep parent_pid'
```

## Fork Calculation Examples

```c
fork();              // 2 processes
fork(); fork();      // 4 processes
for(i=0;i<3;i++) fork();  // 8 processes (2^3)
```

All examples include detailed comments, interview questions, and real-world scenarios!
