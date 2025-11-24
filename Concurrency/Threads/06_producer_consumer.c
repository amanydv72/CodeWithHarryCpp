#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// ===== PRODUCER-CONSUMER PROBLEM WITH CONDITION VARIABLES =====
// Platform: Linux (POSIX Threads)
// Compile: gcc 06_producer_consumer.c -pthread -o 06_producer_consumer
// Run: ./06_producer_consumer

// This is the classic synchronization problem
// Producers create items, consumers consume them
// Buffer has limited size - need synchronization

#define BUFFER_SIZE 10
#define NUM_ITEMS 20

// Shared buffer
int buffer[BUFFER_SIZE];
int count = 0;  // Number of items in buffer

// Synchronization primitives
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t not_full = PTHREAD_COND_INITIALIZER;   // Condition: buffer not full
pthread_cond_t not_empty = PTHREAD_COND_INITIALIZER;  // Condition: buffer not empty

// Statistics
int produced_count = 0;
int consumed_count = 0;

// Producer function
void* producer(void* arg) {
    int thread_id = *((int*)arg);
    
    for(int i = 0; i < NUM_ITEMS; i++) {
        int item = thread_id * 1000 + i;
        
        // Lock mutex
        pthread_mutex_lock(&mutex);
        
        // Wait while buffer is full
        while(count == BUFFER_SIZE) {
            printf("Producer %d: Buffer FULL, waiting...\n", thread_id);
            // pthread_cond_wait() does 3 things atomically:
            // 1. Unlock mutex
            // 2. Wait for signal on condition variable
            // 3. Re-lock mutex when signaled
            pthread_cond_wait(&not_full, &mutex);
        }
        
        // Add item to buffer
        buffer[count] = item;
        count++;
        produced_count++;
        
        printf("Producer %d: Produced %d (buffer count: %d)\n", 
               thread_id, item, count);
        
        // Signal that buffer is not empty
        pthread_cond_signal(&not_empty);
        
        // Unlock mutex
        pthread_mutex_unlock(&mutex);
        
        usleep(100000);  // Sleep 100ms
    }
    
    printf("Producer %d: Finished producing\n", thread_id);
    return NULL;
}

// Consumer function
void* consumer(void* arg) {
    int thread_id = *((int*)arg);
    
    for(int i = 0; i < NUM_ITEMS; i++) {
        // Lock mutex
        pthread_mutex_lock(&mutex);
        
        // Wait while buffer is empty
        while(count == 0) {
            printf("Consumer %d: Buffer EMPTY, waiting...\n", thread_id);
            pthread_cond_wait(&not_empty, &mutex);
        }
        
        // Remove item from buffer
        count--;
        int item = buffer[count];
        consumed_count++;
        
        printf("Consumer %d: Consumed %d (buffer count: %d)\n", 
               thread_id, item, count);
        
        // Signal that buffer is not full
        pthread_cond_signal(&not_full);
        
        // Unlock mutex
        pthread_mutex_unlock(&mutex);
        
        usleep(150000);  // Sleep 150ms (slower than producer)
    }
    
    printf("Consumer %d: Finished consuming\n", thread_id);
    return NULL;
}

int main() {
    printf("========== PRODUCER-CONSUMER PROBLEM ==========\n");
    printf("Buffer size: %d\n", BUFFER_SIZE);
    printf("Items per thread: %d\n", NUM_ITEMS);
    printf("Starting 2 producers and 2 consumers...\n\n");
    
    pthread_t producers[2], consumers[2];
    int prod_ids[2] = {1, 2};
    int cons_ids[2] = {1, 2};
    
    // Create producer threads
    for(int i = 0; i < 2; i++) {
        pthread_create(&producers[i], NULL, producer, &prod_ids[i]);
    }
    
    // Create consumer threads
    for(int i = 0; i < 2; i++) {
        pthread_create(&consumers[i], NULL, consumer, &cons_ids[i]);
    }
    
    // Wait for all producers
    for(int i = 0; i < 2; i++) {
        pthread_join(producers[i], NULL);
    }
    
    // Wait for all consumers
    for(int i = 0; i < 2; i++) {
        pthread_join(consumers[i], NULL);
    }
    
    printf("\n========== FINAL STATISTICS ==========\n");
    printf("Total produced: %d\n", produced_count);
    printf("Total consumed: %d\n", consumed_count);
    printf("Remaining in buffer: %d\n", count);
    printf("Expected total: %d\n", NUM_ITEMS * 2);
    
    // Cleanup
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&not_full);
    pthread_cond_destroy(&not_empty);
    
    return 0;
}

/*
Concepts Learned:
1. Producer-Consumer Problem - classic synchronization problem
2. Bounded Buffer - fixed size buffer shared by threads
3. Condition Variables - wait for specific conditions
4. pthread_cond_t - condition variable type
5. pthread_cond_wait() - wait for condition (releases mutex)
6. pthread_cond_signal() - wake one waiting thread
7. pthread_cond_broadcast() - wake all waiting threads
8. Spurious wakeups - why we use while loop with wait()

Key Points To Remember:
1. Condition variables MUST be used with mutex
2. Always check condition in while loop, not if
   WRONG: if(count == 0) pthread_cond_wait(...)
   RIGHT: while(count == 0) pthread_cond_wait(...)

3. pthread_cond_wait() atomically:
   a) Unlocks mutex
   b) Waits for signal
   c) Re-locks mutex before returning

4. Always hold mutex when calling wait/signal/broadcast

5. signal() wakes ONE thread, broadcast() wakes ALL

6. Condition variable doesn't hold state (unlike semaphore)

Producer-Consumer Pattern:
Producer:
    lock(mutex)
    while(buffer_full)
        wait(not_full, mutex)
    add_to_buffer()
    signal(not_empty)
    unlock(mutex)

Consumer:
    lock(mutex)
    while(buffer_empty)
        wait(not_empty, mutex)
    remove_from_buffer()
    signal(not_full)
    unlock(mutex)

Why While Loop (not If)?
1. Spurious wakeups - thread can wake without signal
2. Multiple consumers - another may consume before this thread runs
3. Condition may change between signal and wakeup

Example of problem with 'if':
Thread A: if(count == 0) wait()  // Waits
Thread B: produces item, signals  // A wakes
Thread C: consumes item before A runs  // count = 0 again
Thread A: resumes, tries to consume  // CRASH! Buffer empty

With 'while':
Thread A: wakes, checks while(count == 0), waits again  // Safe!

Condition Variable API:
Function                           | Purpose
-----------------------------------|----------------------------------
pthread_cond_init(cond, attr)      | Initialize condition variable
pthread_cond_destroy(cond)         | Cleanup
pthread_cond_wait(cond, mutex)     | Wait (releases then re-locks mutex)
pthread_cond_signal(cond)          | Wake one waiting thread
pthread_cond_broadcast(cond)       | Wake all waiting threads

Common Interview Questions:
1. What is the producer-consumer problem?
   - Synchronization problem: producers create items, consumers consume them
   - Need coordination when buffer is full/empty

2. Why do we need condition variables?
   - Efficiently wait for specific conditions without busy-waiting
   - Mutex alone isn't enough (would require polling)

3. Why use while loop instead of if with pthread_cond_wait()?
   - Spurious wakeups, multiple threads, condition may change

4. What does pthread_cond_wait() do?
   - Atomically unlocks mutex and waits for signal
   - Re-locks mutex before returning

5. Difference between signal() and broadcast()?
   - signal(): wakes one waiting thread
   - broadcast(): wakes all waiting threads

6. Can you use condition variable without mutex?
   - NO! Undefined behavior, race conditions

7. What if condition is already true when wait() is called?
   - Thread checks condition first (in while loop)
   - If true, doesn't call wait() at all

8. How is this different from semaphore solution?
   - Condition variables wait for specific conditions
   - Semaphores count resources
   - Both can solve producer-consumer

Interview Tips:
- Draw timeline showing producer/consumer interaction
- Explain spurious wakeup clearly
- Show understanding of atomic unlock-wait-relock
- Mention alternatives (semaphores)
- Discuss performance implications

Common Pitfalls:
1. Using if instead of while for condition check
2. Not holding mutex when calling wait/signal
3. Forgetting to signal after changing shared state
4. Deadlock from incorrect signal usage
5. Signaling wrong condition variable

Best Practices:
1. Always use while loop with condition check
2. Hold mutex when accessing shared state
3. Signal immediately after state change
4. Use broadcast when multiple threads may need to wake
5. Pair each wait with appropriate signal

Variations:
1. Multiple producers, one consumer
2. One producer, multiple consumers
3. Different production/consumption rates
4. Priority consumers
5. Unbounded buffer (dynamic)

Real-World Applications:
1. Task queues (thread pools)
2. Event processing
3. Message passing
4. Pipeline processing
5. Request handling in servers

Performance Considerations:
1. Condition variables avoid busy-waiting
2. Context switches on wait/signal
3. Buffer size affects throughput
4. Balance producer/consumer speeds

Compilation:
gcc 06_producer_consumer.c -pthread -o 06_producer_consumer

Execution:
./06_producer_consumer

Expected Output:
- Producers add items to buffer
- Consumers remove items from buffer
- Waiting messages when buffer full/empty
- Final statistics match expected counts
- No deadlock or data corruption
*/
