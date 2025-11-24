# Concurrency in C (Linux/POSIX)

This folder contains comprehensive examples of concurrent programming in C for Linux systems, covering both **threads** (shared memory) and **processes** (isolated execution).

## Overview

Concurrency allows multiple tasks to make progress simultaneously. In C on Linux, you have two main approaches:

1. **Threads** - Lightweight, shared memory
2. **Processes** - Heavyweight, isolated memory

## Folder Structure

```
Concurrency/
├── Threads/          # POSIX Threads (pthreads)
│   ├── 01_thread_creation.c
│   ├── 02_thread_with_arguments.c
│   ├── 03_mutex.c
│   ├── 04_race_condition.c
│   ├── 05_semaphore.c
│   ├── 06_producer_consumer.c
│   └── README.md
│
└── Processes/        # Process Management
    ├── 01_fork_basic.c
    ├── 02_fork_exec.c
    ├── 03_wait_waitpid.c
    ├── 04_pipe.c
    ├── 05_signals.c
    ├── 06_zombie_orphan.c
    └── README.md
```

## Threads vs Processes

| Aspect               | Threads                    | Processes                  |
|----------------------|----------------------------|----------------------------|
| **Creation**         | Faster (lightweight)       | Slower (heavyweight)       |
| **Memory**           | Shared memory space        | Separate memory space      |
| **Communication**    | Direct (shared variables)  | IPC (pipes, signals)       |
| **Synchronization**  | Mutex, semaphore           | Signals, wait()            |
| **Context Switch**   | Faster                     | Slower                     |
| **Failure**          | One crash kills all        | Isolated failures          |
| **Use Case**         | Shared data, I/O tasks     | Isolation, security        |
| **Creation Cost**    | Low                        | High                       |

## When to Use Threads

✅ **Use threads when:**
- Need to share data between tasks
- Performing I/O-bound operations (network, file)
- Need lightweight, fast task switching
- Working with GUI applications
- Parallel computation on shared data

**Examples:**
- Web server handling multiple requests
- Video player (decode, render, audio)
- Database query processing
- Producer-consumer patterns

## When to Use Processes

✅ **Use processes when:**
- Need complete isolation
- Security is critical
- Running untrusted code
- Want fault tolerance
- Executing different programs

**Examples:**
- Web browser tabs (isolation)
- Shell executing commands
- Microservices architecture
- Parallel processing of independent tasks
- Sandboxing untrusted code

## Getting Started

### Threads
```bash
cd Threads
gcc 01_thread_creation.c -pthread -o thread_demo
./thread_demo
```

### Processes
```bash
cd Processes
gcc 01_fork_basic.c -o fork_demo
./fork_demo
```

## Key Concepts

### Thread Programming
- **Creation:** `pthread_create()`, `pthread_join()`
- **Synchronization:** Mutex, semaphore, condition variables
- **Problems:** Race conditions, deadlocks
- **Header:** `pthread.h`
- **Compile Flag:** `-pthread`

### Process Programming
- **Creation:** `fork()`, `exec()`
- **Synchronization:** `wait()`, `waitpid()`
- **Communication:** Pipes, signals, shared memory
- **Problems:** Zombies, orphans
- **Headers:** `unistd.h`, `sys/wait.h`, `signal.h`

## Common Interview Questions

### General Concurrency
1. **Process vs Thread?**
   - Process: independent execution, separate memory
   - Thread: shares memory, lighter weight

2. **What is race condition?**
   - Multiple threads accessing shared data simultaneously
   - Outcome depends on timing

3. **What is deadlock?**
   - Two+ threads waiting for resources held by each other
   - System hangs

### Thread-Specific
4. **What is mutex?**
   - Mutual exclusion lock
   - Only one thread can hold at a time

5. **Semaphore vs Mutex?**
   - Mutex: binary lock (1 resource)
   - Semaphore: counting (n resources)

6. **What are condition variables?**
   - Wait for condition to become true
   - Used with mutex for signaling

### Process-Specific
7. **What does fork() return?**
   - Child: 0, Parent: child PID, Error: -1

8. **What is zombie process?**
   - Terminated child whose parent didn't call wait()

9. **How do processes communicate?**
   - Pipes, signals, shared memory, message queues

10. **exec() vs fork()?**
    - fork(): create new process (same program)
    - exec(): replace process with new program

## Synchronization Primitives

### For Threads
```c
pthread_mutex_t      // Mutual exclusion
sem_t                // Semaphore (counting)
pthread_cond_t       // Condition variable
pthread_barrier_t    // Barrier synchronization
```

### For Processes
```c
wait(), waitpid()    // Wait for child
pipe()               // Unidirectional communication
kill()               // Send signals
sem_open()           // Named semaphore
```

## Common Problems and Solutions

### 1. Race Condition
**Problem:** Shared data corruption
```c
// Thread A and B both increment counter
counter++;  // Not atomic!
```
**Solution:** Use mutex
```c
pthread_mutex_lock(&mutex);
counter++;
pthread_mutex_unlock(&mutex);
```

### 2. Deadlock
**Problem:** Circular wait for resources
```c
Thread A: locks mutex1, wants mutex2
Thread B: locks mutex2, wants mutex1
```
**Solution:** Lock ordering, trylock, timeout

### 3. Zombie Process
**Problem:** Child terminated but not cleaned up
```c
fork();  // Parent never calls wait()
```
**Solution:** Call wait() or handle SIGCHLD
```c
wait(NULL);  // Clean up zombie
```

### 4. Starvation
**Problem:** Thread never gets resource
**Solution:** Fair scheduling, priority queues

## Best Practices

### Thread Programming
1. ✅ Always initialize mutex/semaphore
2. ✅ Always unlock mutex after lock
3. ✅ Use condition variables for wait-notify
4. ✅ Avoid busy waiting
5. ✅ Join threads before program exit
6. ✅ Use thread-safe functions

### Process Programming
1. ✅ Always call wait() for children
2. ✅ Check fork() return value
3. ✅ Close unused pipe ends
4. ✅ Handle signals properly
5. ✅ Use async-signal-safe functions in handlers
6. ✅ Avoid fork bombs

## Debugging Tips

### Thread Debugging
```bash
# Compile with debug symbols
gcc -g -pthread program.c -o program

# Run with helgrind (race detection)
valgrind --tool=helgrind ./program

# Run with drd (deadlock detection)
valgrind --tool=drd ./program
```

### Process Debugging
```bash
# View all processes
ps aux

# Find zombies
ps aux | grep defunct

# Process tree
pstree -p

# Send signals for testing
kill -USR1 <PID>
```

## Platform Requirements

- **Operating System:** Linux (POSIX-compliant)
- **Compiler:** gcc
- **Libraries:** pthread (for threads)

**Important:** These examples are Linux-specific. Windows users should use:
- WSL (Windows Subsystem for Linux)
- Linux VM (VirtualBox, VMware)
- Docker with Linux container

## Learning Path

### Beginner
1. Start with `Processes/01_fork_basic.c` - understand process creation
2. Learn `Threads/01_thread_creation.c` - basic threading
3. Study synchronization - mutex and semaphore

### Intermediate
4. Master `Processes/04_pipe.c` - IPC
5. Understand `Threads/04_race_condition.c` - concurrency bugs
6. Practice `Threads/06_producer_consumer.c` - classic problem

### Advanced
7. Study `Processes/05_signals.c` - asynchronous handling
8. Prevent `Processes/06_zombie_orphan.c` issues
9. Optimize with proper synchronization strategies

## Real-World Applications

### Thread Applications
- Web servers (Apache worker threads)
- Databases (connection pools)
- Video players (decode + render)
- Game engines (physics + rendering)

### Process Applications
- Shells (bash, zsh)
- Web browsers (tab isolation)
- Web servers (Apache prefork)
- Container orchestration

## Performance Comparison

```
Operation          | Threads    | Processes
-------------------|------------|------------
Creation time      | ~1-5 µs    | ~50-100 µs
Context switch     | ~1-2 µs    | ~5-10 µs
Memory overhead    | ~1-2 MB    | Full copy
Communication      | Fast       | Slower (IPC)
```

## Interview Preparation Checklist

- [ ] Explain thread vs process with examples
- [ ] Demonstrate race condition and fix
- [ ] Write mutex-protected critical section
- [ ] Create pipe for parent-child communication
- [ ] Handle zombie process prevention
- [ ] Implement producer-consumer
- [ ] Explain deadlock conditions
- [ ] Write signal handler
- [ ] Calculate processes from forks (2^n)
- [ ] Describe when to use threads vs processes

## Additional Resources

### Man Pages
```bash
man pthread_create
man fork
man exec
man wait
man pipe
man signal
```

### Books
- "Advanced Programming in the UNIX Environment" (APUE)
- "Programming with POSIX Threads" by David Butenhof
- "The Linux Programming Interface" by Michael Kerrisk

### Online
- POSIX Threads Programming (LLNL)
- Linux man pages (man7.org)
- Stack Overflow - concurrency tag

## Compilation Quick Reference

```bash
# Thread programs (need -pthread)
gcc filename.c -pthread -o output

# Process programs (no special flags)
gcc filename.c -o output

# With debug symbols
gcc -g filename.c -pthread -o output

# With all warnings
gcc -Wall -Wextra filename.c -pthread -o output
```

## Common Errors and Solutions

| Error                          | Cause                     | Solution                  |
|--------------------------------|---------------------------|---------------------------|
| Segmentation fault             | Data race                 | Use mutex                 |
| Deadlock                       | Circular wait             | Lock ordering             |
| Zombie processes               | No wait()                 | Call wait()               |
| Pipe blocking                  | Didn't close write end    | Close unused ends         |
| Thread not terminating         | Infinite loop             | Use exit condition        |

All examples include extensive comments, interview questions, and real-world scenarios. Start with the basics and progress through increasingly complex patterns!

---

**For detailed information, see:**
- `Threads/README.md` - Thread programming guide
- `Processes/README.md` - Process management guide
