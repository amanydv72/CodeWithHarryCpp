# Threads (POSIX pthreads)

This folder contains comprehensive examples of multi-threading in C using POSIX pthreads library for Linux.

## Files Included

### 01_thread_creation.c
**Thread Creation and Joining**
- `pthread_create()` - create new threads
- `pthread_join()` - wait for thread termination
- `pthread_self()` - get thread ID
- Multiple threads execution
- Understanding thread lifecycle

**Compile:** `gcc 01_thread_creation.c -pthread -o 01_thread_creation`

### 02_thread_with_arguments.c
**Passing Arguments to Threads**
- Passing single values (int, string)
- Passing structures for multiple values
- Retrieving return values from threads
- Array of threads with different arguments
- Memory management for thread arguments

**Compile:** `gcc 02_thread_with_arguments.c -pthread -o 02_thread_with_arguments`

### 03_mutex.c
**Mutex for Synchronization**
- `pthread_mutex_t` - mutex data type
- `pthread_mutex_lock/unlock()` - critical section protection
- Race condition demonstration
- Bank account example with deposits/withdrawals
- Lost updates problem and solution

**Compile:** `gcc 03_mutex.c -pthread -o 03_mutex`

### 04_race_condition.c
**Race Conditions and Solutions**
- What is a race condition
- Demonstrating data corruption
- Read-Modify-Write problems
- Multiple variable consistency
- Mutex-based solutions

**Compile:** `gcc 04_race_condition.c -pthread -o 04_race_condition`

### 05_semaphore.c
**Semaphores for Thread Coordination**
- Binary semaphore (mutex-like)
- Counting semaphore (resource pool)
- `sem_wait()` and `sem_post()`
- Signaling between threads
- Producer-consumer with semaphores

**Compile:** `gcc 05_semaphore.c -pthread -o 05_semaphore`

### 06_producer_consumer.c
**Producer-Consumer Problem**
- Condition variables (`pthread_cond_t`)
- `pthread_cond_wait()` - wait for condition
- `pthread_cond_signal()` - notify waiting threads
- Bounded buffer implementation
- Why use while loop with condition variables

**Compile:** `gcc 06_producer_consumer.c -pthread -o 06_producer_consumer`

## Compilation Instructions

All thread examples MUST be compiled with `-pthread` flag:

```bash
gcc filename.c -pthread -o output_name
```

**Important:** Do NOT use just `-lpthread`, use `-pthread` (it sets proper flags)

## Running the Programs

```bash
./01_thread_creation
./02_thread_with_arguments
./03_mutex
./04_race_condition
./05_semaphore
./06_producer_consumer
```

## Key Concepts

### Thread Basics
- Threads share same address space
- Lighter than processes
- Faster context switching
- Need synchronization for shared data

### Synchronization Primitives
| Primitive   | Purpose                    | Use Case                    |
|-------------|----------------------------|-----------------------------|
| Mutex       | Mutual exclusion           | Protect critical sections   |
| Semaphore   | Counting/signaling         | Resource pools, coordination|
| Cond Var    | Wait for conditions        | Producer-consumer patterns  |

### Thread vs Process
| Feature          | Thread                | Process                    |
|------------------|-----------------------|----------------------------|
| Memory           | Shared                | Separate                   |
| Creation time    | Fast                  | Slow                       |
| Communication    | Easy (shared memory)  | IPC needed                 |
| Overhead         | Low                   | High                       |

## Common Interview Topics

1. **What is a race condition?**
   - Multiple threads accessing shared data without synchronization

2. **Mutex vs Semaphore**
   - Mutex: binary lock for mutual exclusion
   - Semaphore: counting mechanism for signaling

3. **Producer-Consumer Problem**
   - Classic synchronization problem
   - Solved with mutex + condition variables or semaphores

4. **Why use while loop with pthread_cond_wait()?**
   - Spurious wakeups
   - Multiple consumers competing
   - Condition may change before thread runs

5. **What is deadlock?**
   - Two or more threads waiting for each other
   - Prevention: lock ordering, timeout, avoid nested locks

## Best Practices

1. **Always compile with -pthread**
2. **Close/join threads** - prevent resource leaks
3. **Keep critical sections small** - better performance
4. **Use RAII in C++** - automatic unlock
5. **Avoid nested locks** - deadlock risk
6. **Check return values** - error handling

## Debugging Tips

```bash
# Thread sanitizer (detects race conditions)
gcc -fsanitize=thread -g filename.c -pthread -o output

# Run with debugging
gdb ./output

# Check thread count
ps -eLf | grep program_name
```

## Platform Requirements

- **OS:** Linux (POSIX-compliant)
- **Compiler:** gcc with pthread support
- **Libraries:** pthread (usually built-in)

**Note:** These examples are written for Linux and won't compile/run on Windows without modifications (use WSL or Linux VM)

## Learning Path

1. Start with `01_thread_creation.c` - understand basics
2. Move to `02_thread_with_arguments.c` - parameter passing
3. Study `03_mutex.c` - critical sections
4. Analyze `04_race_condition.c` - common pitfall
5. Learn `05_semaphore.c` - coordination
6. Master `06_producer_consumer.c` - real-world pattern

## Additional Resources

- `man pthread_create`
- `man pthread_mutex_init`
- `man sem_init`
- POSIX Threads Programming: https://computing.llnl.gov/tutorials/pthreads/

## Common Errors

1. **Forgot -pthread flag**
   ```
   Error: undefined reference to pthread_create
   Solution: Add -pthread flag
   ```

2. **Deadlock**
   ```
   Program hangs
   Solution: Check lock ordering, use timeout
   ```

3. **Race condition**
   ```
   Inconsistent results
   Solution: Add mutex protection
   ```

## Interview Preparation Checklist

- [ ] Understand thread creation and joining
- [ ] Know difference between thread and process
- [ ] Explain race conditions with examples
- [ ] Demonstrate mutex usage
- [ ] Solve producer-consumer problem
- [ ] Explain deadlock and prevention
- [ ] Know semaphore vs mutex differences
- [ ] Understand condition variables

All examples include detailed comments, interview tips, and common pitfalls!
