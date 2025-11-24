#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

// ===== SEMAPHORE FOR THREAD SYNCHRONIZATION =====
// Platform: Linux (POSIX Threads)
// Compile: gcc 05_semaphore.c -pthread -o 05_semaphore
// Run: ./05_semaphore

// Semaphore is a signaling mechanism
// Unlike mutex (lock/unlock), semaphore maintains a count
// Used for: signaling between threads, resource counting

// === Example 1: Binary Semaphore (similar to mutex) ===
int shared_resource = 0;
sem_t binary_sem;

void* increment_with_semaphore(void* arg) {
    int loops = *((int*)arg);
    
    for(int i = 0; i < loops; i++) {
        sem_wait(&binary_sem);  // Decrement semaphore (wait if 0)
        
        // Critical section
        shared_resource++;
        
        sem_post(&binary_sem);  // Increment semaphore (signal)
    }
    
    return NULL;
}

// === Example 2: Counting Semaphore (Resource Pool) ===
#define MAX_RESOURCES 3

sem_t resource_sem;
int available_resources = MAX_RESOURCES;
pthread_mutex_t print_mutex = PTHREAD_MUTEX_INITIALIZER;

void* use_resource(void* arg) {
    int thread_id = *((int*)arg);
    
    pthread_mutex_lock(&print_mutex);
    printf("Thread %d: Requesting resource...\n", thread_id);
    pthread_mutex_unlock(&print_mutex);
    
    // Wait for resource (blocks if count is 0)
    sem_wait(&resource_sem);
    
    pthread_mutex_lock(&print_mutex);
    printf("Thread %d: Got resource! Using it...\n", thread_id);
    pthread_mutex_unlock(&print_mutex);
    
    // Simulate resource usage
    sleep(2);
    
    pthread_mutex_lock(&print_mutex);
    printf("Thread %d: Released resource\n", thread_id);
    pthread_mutex_unlock(&print_mutex);
    
    // Release resource
    sem_post(&resource_sem);
    
    return NULL;
}

// === Example 3: Signaling Between Threads ===
sem_t sem_signal;
int data_ready = 0;

void* producer_signal(void* arg) {
    printf("Producer: Preparing data...\n");
    sleep(2);  // Simulate work
    
    data_ready = 42;
    printf("Producer: Data ready! Signaling consumer...\n");
    
    sem_post(&sem_signal);  // Signal consumer
    
    return NULL;
}

void* consumer_signal(void* arg) {
    printf("Consumer: Waiting for data...\n");
    
    sem_wait(&sem_signal);  // Wait for signal from producer
    
    printf("Consumer: Received signal! Data = %d\n", data_ready);
    
    return NULL;
}

// === Example 4: Multiple Producers and Consumers ===
#define BUFFER_SIZE 5

int buffer[BUFFER_SIZE];
int in = 0;  // Producer index
int out = 0; // Consumer index

sem_t empty_slots;  // Count of empty slots
sem_t full_slots;   // Count of full slots
pthread_mutex_t buffer_mutex;

void* producer(void* arg) {
    int thread_id = *((int*)arg);
    
    for(int i = 0; i < 10; i++) {
        int item = thread_id * 100 + i;
        
        // Wait for empty slot
        sem_wait(&empty_slots);
        
        // Lock buffer
        pthread_mutex_lock(&buffer_mutex);
        
        // Produce item
        buffer[in] = item;
        printf("Producer %d: Produced %d at index %d\n", 
               thread_id, item, in);
        in = (in + 1) % BUFFER_SIZE;
        
        pthread_mutex_unlock(&buffer_mutex);
        
        // Signal full slot available
        sem_post(&full_slots);
        
        usleep(100000);  // 100ms
    }
    
    return NULL;
}

void* consumer(void* arg) {
    int thread_id = *((int*)arg);
    
    for(int i = 0; i < 10; i++) {
        // Wait for full slot
        sem_wait(&full_slots);
        
        // Lock buffer
        pthread_mutex_lock(&buffer_mutex);
        
        // Consume item
        int item = buffer[out];
        printf("Consumer %d: Consumed %d from index %d\n", 
               thread_id, item, out);
        out = (out + 1) % BUFFER_SIZE;
        
        pthread_mutex_unlock(&buffer_mutex);
        
        // Signal empty slot available
        sem_post(&empty_slots);
        
        usleep(150000);  // 150ms
    }
    
    return NULL;
}

int main() {
    printf("========== SEMAPHORE EXAMPLES ==========\n\n");
    
    // === Test 1: Binary Semaphore ===
    printf("--- Test 1: Binary Semaphore ---\n");
    sem_init(&binary_sem, 0, 1);  // Initialize with value 1
    
    pthread_t t1, t2;
    int iterations = 100000;
    
    pthread_create(&t1, NULL, increment_with_semaphore, &iterations);
    pthread_create(&t2, NULL, increment_with_semaphore, &iterations);
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    
    printf("Expected: %d, Actual: %d\n\n", iterations * 2, shared_resource);
    sem_destroy(&binary_sem);
    
    // === Test 2: Counting Semaphore (Resource Pool) ===
    printf("--- Test 2: Counting Semaphore (Resource Pool) ---\n");
    printf("Max %d resources available. Starting 5 threads...\n\n", MAX_RESOURCES);
    
    sem_init(&resource_sem, 0, MAX_RESOURCES);  // Initialize with count
    
    pthread_t threads[5];
    int thread_ids[5];
    
    for(int i = 0; i < 5; i++) {
        thread_ids[i] = i + 1;
        pthread_create(&threads[i], NULL, use_resource, &thread_ids[i]);
    }
    
    for(int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }
    
    sem_destroy(&resource_sem);
    printf("\n");
    
    // === Test 3: Signaling ===
    printf("--- Test 3: Signaling Between Threads ---\n");
    sem_init(&sem_signal, 0, 0);  // Initialize with 0 (consumer waits)
    
    pthread_t prod, cons;
    pthread_create(&cons, NULL, consumer_signal, NULL);
    pthread_create(&prod, NULL, producer_signal, NULL);
    
    pthread_join(prod, NULL);
    pthread_join(cons, NULL);
    
    sem_destroy(&sem_signal);
    printf("\n");
    
    // === Test 4: Producer-Consumer with Semaphores ===
    printf("--- Test 4: Producer-Consumer Problem ---\n");
    printf("Buffer size: %d\n", BUFFER_SIZE);
    printf("2 Producers, 2 Consumers\n\n");
    
    sem_init(&empty_slots, 0, BUFFER_SIZE);  // All slots empty initially
    sem_init(&full_slots, 0, 0);             // No full slots initially
    pthread_mutex_init(&buffer_mutex, NULL);
    
    pthread_t producers[2], consumers[2];
    int prod_ids[2] = {1, 2};
    int cons_ids[2] = {1, 2};
    
    for(int i = 0; i < 2; i++) {
        pthread_create(&producers[i], NULL, producer, &prod_ids[i]);
        pthread_create(&consumers[i], NULL, consumer, &cons_ids[i]);
    }
    
    for(int i = 0; i < 2; i++) {
        pthread_join(producers[i], NULL);
        pthread_join(consumers[i], NULL);
    }
    
    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);
    pthread_mutex_destroy(&buffer_mutex);
    
    printf("\nAll tests completed!\n");
    
    return 0;
}

/*
Concepts Learned:
1. Semaphore - synchronization primitive with integer counter
2. sem_t - semaphore data type
3. sem_init(sem, pshared, value) - initialize semaphore
4. sem_wait(sem) - decrement (P operation) - blocks if 0
5. sem_post(sem) - increment (V operation) - never blocks
6. sem_destroy(sem) - cleanup semaphore
7. Binary semaphore - acts like mutex (value 0 or 1)
8. Counting semaphore - manages resource pool (value >= 0)
9. Signaling mechanism - thread coordination

Key Points To Remember:
1. Semaphore maintains a non-negative integer counter
2. sem_wait() decrements counter, blocks if counter is 0
3. sem_post() increments counter, wakes one waiting thread
4. Binary semaphore (initial value 1) ≈ mutex
5. Counting semaphore tracks number of available resources
6. Semaphore has no ownership - any thread can post
7. Useful for producer-consumer, resource pools, signaling

Semaphore vs Mutex:
Feature          | Mutex                  | Semaphore
-----------------|------------------------|---------------------------
Purpose          | Mutual exclusion       | Signaling, counting
Ownership        | Yes (lock/unlock same) | No (any thread can post)
Value            | Binary (locked/free)   | Integer >= 0
Use case         | Protect critical       | Resource counting,
                 | section                | thread coordination

Semaphore Operations:
Operation        | Effect                 | Blocks?
-----------------|------------------------|------------------
sem_init(s,0,n)  | Initialize with n      | No
sem_wait(s)      | Decrement counter      | Yes (if counter=0)
sem_post(s)      | Increment counter      | No
sem_destroy(s)   | Cleanup                | No

Common Usage Patterns:
1. Binary Semaphore (mutex alternative):
   sem_init(&sem, 0, 1);
   sem_wait(&sem);  // Lock
   // Critical section
   sem_post(&sem);  // Unlock

2. Signaling:
   sem_init(&sem, 0, 0);
   Thread 1: sem_wait(&sem);  // Wait for signal
   Thread 2: sem_post(&sem);  // Send signal

3. Resource Pool:
   sem_init(&sem, 0, N);  // N resources
   sem_wait(&sem);        // Acquire resource
   // Use resource
   sem_post(&sem);        // Release resource

4. Producer-Consumer:
   sem_init(&empty, 0, N);  // N empty slots
   sem_init(&full, 0, 0);   // 0 full slots
   Producer: sem_wait(&empty), produce, sem_post(&full)
   Consumer: sem_wait(&full), consume, sem_post(&empty)

Common Interview Questions:
1. What is a semaphore?
   - Synchronization primitive with integer counter for signaling

2. Difference between binary and counting semaphore?
   - Binary: value 0 or 1 (like mutex)
   - Counting: value >= 0 (resource counting)

3. Difference between semaphore and mutex?
   - Mutex: ownership, mutual exclusion
   - Semaphore: no ownership, signaling, counting

4. When to use semaphore vs mutex?
   - Mutex: protecting shared data
   - Semaphore: signaling, resource pools, producer-consumer

5. Can semaphore value be negative?
   - POSIX semaphores: NO (always >= 0)
   - Classic semaphores: Yes (negative = waiting threads)

6. What happens if sem_post() is called too many times?
   - Counter increases, may exceed initial value
   - Can lead to logical errors

7. Explain producer-consumer problem with semaphores
   - Two semaphores: empty_slots, full_slots
   - Producer waits for empty, signals full
   - Consumer waits for full, signals empty

Interview Tips:
- Explain difference from mutex clearly
- Draw diagrams for producer-consumer
- Mention P (wait) and V (post) terminology
- Discuss resource pool use case
- Show understanding of signaling vs locking

Common Pitfalls:
1. Forgetting to initialize semaphore
2. Mismatched wait/post (unbalanced)
3. Using semaphore when mutex is more appropriate
4. Not destroying semaphore (resource leak)
5. Deadlock with multiple semaphores

Best Practices:
1. Use mutex for mutual exclusion (clearer intent)
2. Use semaphore for signaling and counting
3. Initialize with correct initial value
4. Always destroy when done
5. Document semaphore purpose clearly

Real-World Examples:
1. Database connection pool (counting semaphore)
2. Thread pool (resource availability)
3. Rate limiting (max concurrent requests)
4. Event notification (signaling)

Compilation:
gcc 05_semaphore.c -pthread -o 05_semaphore

Execution:
./05_semaphore

Expected Output:
- Binary semaphore works like mutex
- Resource pool limits concurrent access to 3 threads
- Signaling shows thread coordination
- Producer-consumer demonstrates classic problem solution
*/
