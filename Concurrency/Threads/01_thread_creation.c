#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// ===== BASIC THREAD CREATION AND JOINING =====
// Platform: Linux (POSIX Threads)
// Compile: gcc 01_thread_creation.c -pthread -o 01_thread_creation
// Run: ./01_thread_creation

// Thread function - this will be executed by the new thread
// Must have signature: void* function_name(void* arg)
void* thread_function(void* arg) {
    printf("Inside thread function\n");
    printf("Thread ID: %lu\n", pthread_self());
    
    // Simulate some work
    sleep(1);
    
    printf("Thread function completed\n");
    
    // Return value (can be retrieved by pthread_join)
    return NULL;
}

// Another thread function with loop
void* counting_thread(void* arg) {
    for(int i = 1; i <= 5; i++) {
        printf("Thread counting: %d\n", i);
        sleep(1);
    }
    return NULL;
}

int main() {
    printf("========== THREAD CREATION BASICS ==========\n\n");
    
    // pthread_t is the thread identifier type
    pthread_t thread1, thread2;
    int result;
    
    printf("Main thread ID: %lu\n", pthread_self());
    printf("Creating thread1...\n\n");
    
    // pthread_create() creates a new thread
    // Parameters:
    // 1. pthread_t* thread - pointer to thread identifier
    // 2. const pthread_attr_t* attr - thread attributes (NULL for default)
    // 3. void* (*start_routine)(void*) - function to execute
    // 4. void* arg - argument to pass to the function
    result = pthread_create(&thread1, NULL, thread_function, NULL);
    
    if(result != 0) {
        fprintf(stderr, "Error creating thread1\n");
        exit(1);
    }
    
    printf("Creating thread2...\n\n");
    result = pthread_create(&thread2, NULL, counting_thread, NULL);
    
    if(result != 0) {
        fprintf(stderr, "Error creating thread2\n");
        exit(1);
    }
    
    // Main thread continues execution
    printf("Main thread continues while child threads run...\n\n");
    
    // pthread_join() waits for a thread to terminate
    // This is similar to wait() for processes
    // Parameters:
    // 1. pthread_t thread - thread to wait for
    // 2. void** retval - pointer to store return value (NULL if not needed)
    printf("Main thread waiting for thread1 to finish...\n");
    pthread_join(thread1, NULL);
    printf("Thread1 joined\n\n");
    
    printf("Main thread waiting for thread2 to finish...\n");
    pthread_join(thread2, NULL);
    printf("Thread2 joined\n\n");
    
    printf("All threads completed. Main thread exiting.\n");
    
    return 0;
}

/*
Concepts Learned:
1. pthread_t - Data type for thread identifier
2. pthread_create() - Create a new thread
3. pthread_join() - Wait for thread termination (blocking call)
4. pthread_self() - Get ID of calling thread
5. Thread function signature: void* function_name(void* arg)
6. Threads share the same address space (memory) as parent process
7. Each thread has its own stack but shares heap, data, and code segments

Key Points To Remember:
1. Always compile with -pthread flag: gcc file.c -pthread -o output
2. pthread_create() returns 0 on success, error number on failure
3. pthread_join() blocks until the specified thread terminates
4. If you don't join a thread, it becomes a "detached" thread (may cause resource leak)
5. Threads execute concurrently - order is not guaranteed
6. Main thread terminates when main() returns - may kill child threads
7. Use pthread_join() to ensure child threads complete before main exits

Thread vs Process:
Feature          | Thread                    | Process
-----------------|---------------------------|---------------------------
Memory           | Shared address space      | Separate address space
Creation time    | Faster                    | Slower
Context switch   | Faster                    | Slower
Communication    | Easy (shared memory)      | IPC needed (pipes, etc.)
Resource usage   | Less overhead             | More overhead
Safety           | Need synchronization      | More isolated

Common Interview Questions:
1. What is the difference between thread and process?
   - Threads share memory, processes don't. Threads are lightweight.

2. What happens if you don't call pthread_join()?
   - Thread becomes detached, resources may not be freed properly.
   - Main thread may exit before child threads complete.

3. What is the purpose of pthread_join()?
   - Wait for thread termination, synchronize threads, retrieve return value.

4. Can multiple threads execute the same function?
   - Yes, each thread gets its own stack and execution context.

5. What is thread ID and how to get it?
   - pthread_t is thread ID type, pthread_self() returns current thread ID.

6. Why compile with -pthread flag?
   - Links pthread library and sets proper compilation flags.

Interview Tips:
- Understand the difference between concurrency and parallelism
- Know when to use threads vs processes
- Be familiar with thread synchronization primitives
- Understand shared memory issues in multithreading
- Practice explaining race conditions

Compilation:
gcc 01_thread_creation.c -pthread -o 01_thread_creation

Execution:
./01_thread_creation

Expected Output:
- Main thread creates two child threads
- Both child threads execute concurrently
- Main thread waits for both to complete
- Thread IDs are displayed
- Order may vary due to concurrent execution
*/
