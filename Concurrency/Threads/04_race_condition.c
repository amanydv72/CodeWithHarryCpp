#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// ===== RACE CONDITION DEMONSTRATION AND FIX =====
// Platform: Linux (POSIX Threads)
// Compile: gcc 04_race_condition.c -pthread -o 04_race_condition
// Run: ./04_race_condition

// Shared counter (global variable - shared by all threads)
int counter = 0;

// Mutex for protecting the counter
pthread_mutex_t counter_mutex;

// === SCENARIO 1: Race Condition (NO synchronization) ===
void* unsafe_increment(void* arg) {
    int loops = *((int*)arg);
    
    for(int i = 0; i < loops; i++) {
        // DANGEROUS: Read-Modify-Write without protection
        // Multiple threads can interleave here!
        counter++;  // This is NOT atomic!
        
        // What actually happens:
        // 1. Read current value of counter
        // 2. Add 1 to it
        // 3. Write back to counter
        // Another thread can interfere between these steps!
    }
    
    return NULL;
}

// === SCENARIO 2: Fixed with Mutex (SAFE) ===
void* safe_increment(void* arg) {
    int loops = *((int*)arg);
    
    for(int i = 0; i < loops; i++) {
        // SAFE: Lock protects the critical section
        pthread_mutex_lock(&counter_mutex);
        counter++;  // Only one thread can execute this at a time
        pthread_mutex_unlock(&counter_mutex);
    }
    
    return NULL;
}

// === SCENARIO 3: Race Condition with Multiple Operations ===
typedef struct {
    int x;
    int y;
} Point;

Point shared_point = {0, 0};
pthread_mutex_t point_mutex;

// UNSAFE: Updates both x and y without protection
void* unsafe_update_point(void* arg) {
    int val = *((int*)arg);
    
    for(int i = 0; i < 10000; i++) {
        // Race condition: Another thread can read between these two writes!
        shared_point.x = val;
        // If another thread reads here, x and y will be inconsistent
        shared_point.y = val;
    }
    
    return NULL;
}

// SAFE: Updates both x and y atomically
void* safe_update_point(void* arg) {
    int val = *((int*)arg);
    
    for(int i = 0; i < 10000; i++) {
        pthread_mutex_lock(&point_mutex);
        // Both updates happen atomically - no interference
        shared_point.x = val;
        shared_point.y = val;
        pthread_mutex_unlock(&point_mutex);
    }
    
    return NULL;
}

// Check if point is consistent (x should equal y)
void* check_point_consistency(void* arg) {
    int inconsistencies = 0;
    
    for(int i = 0; i < 100000; i++) {
        // Read without lock to detect race condition
        int x = shared_point.x;
        int y = shared_point.y;
        
        if(x != y) {
            inconsistencies++;
        }
    }
    
    int* result = malloc(sizeof(int));
    *result = inconsistencies;
    return result;
}

int main() {
    printf("========== RACE CONDITION DEMONSTRATION ==========\n\n");
    
    // === Test 1: Simple counter race condition ===
    printf("--- Test 1: Counter Race Condition ---\n");
    printf("Two threads each increment counter 1,000,000 times\n\n");
    
    pthread_t t1, t2;
    int iterations = 1000000;
    
    // WITHOUT mutex (race condition)
    printf("WITHOUT Mutex Protection:\n");
    counter = 0;
    
    pthread_create(&t1, NULL, unsafe_increment, &iterations);
    pthread_create(&t2, NULL, unsafe_increment, &iterations);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    
    printf("Expected value: %d\n", iterations * 2);
    printf("Actual value: %d\n", counter);
    printf("Lost updates: %d\n", (iterations * 2) - counter);
    printf("Data corruption: %s\n\n", 
           (counter == iterations * 2) ? "NO" : "YES");
    
    // WITH mutex (thread-safe)
    printf("WITH Mutex Protection:\n");
    counter = 0;
    pthread_mutex_init(&counter_mutex, NULL);
    
    pthread_create(&t1, NULL, safe_increment, &iterations);
    pthread_create(&t2, NULL, safe_increment, &iterations);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    
    printf("Expected value: %d\n", iterations * 2);
    printf("Actual value: %d\n", counter);
    printf("Lost updates: %d\n", (iterations * 2) - counter);
    printf("Data corruption: %s\n\n", 
           (counter == iterations * 2) ? "NO" : "YES");
    
    pthread_mutex_destroy(&counter_mutex);
    
    // === Test 2: Multiple variable race condition ===
    printf("--- Test 2: Multiple Variable Race Condition ---\n");
    printf("Two threads update point (x,y), third checks consistency\n\n");
    
    // WITHOUT mutex
    printf("WITHOUT Mutex Protection:\n");
    shared_point.x = 0;
    shared_point.y = 0;
    
    pthread_t writer1, writer2, checker;
    int val1 = 100, val2 = 200;
    
    pthread_create(&writer1, NULL, unsafe_update_point, &val1);
    pthread_create(&writer2, NULL, unsafe_update_point, &val2);
    pthread_create(&checker, NULL, check_point_consistency, NULL);
    
    pthread_join(writer1, NULL);
    pthread_join(writer2, NULL);
    
    void* checker_result;
    pthread_join(checker, &checker_result);
    
    int inconsistencies = *((int*)checker_result);
    printf("Inconsistencies detected: %d\n", inconsistencies);
    printf("Final point: (%d, %d)\n", shared_point.x, shared_point.y);
    printf("Consistent: %s\n\n", (shared_point.x == shared_point.y) ? "YES" : "NO");
    free(checker_result);
    
    // WITH mutex
    printf("WITH Mutex Protection:\n");
    shared_point.x = 0;
    shared_point.y = 0;
    pthread_mutex_init(&point_mutex, NULL);
    
    pthread_create(&writer1, NULL, safe_update_point, &val1);
    pthread_create(&writer2, NULL, safe_update_point, &val2);
    
    pthread_join(writer1, NULL);
    pthread_join(writer2, NULL);
    
    printf("Final point: (%d, %d)\n", shared_point.x, shared_point.y);
    printf("Consistent: %s\n\n", (shared_point.x == shared_point.y) ? "YES" : "NO");
    
    pthread_mutex_destroy(&point_mutex);
    
    printf("========== SUMMARY ==========\n");
    printf("Race conditions occur when:\n");
    printf("1. Multiple threads access shared data\n");
    printf("2. At least one thread modifies the data\n");
    printf("3. No synchronization mechanism is used\n\n");
    printf("Solution: Use mutex to protect critical sections!\n");
    
    return 0;
}

/*
Concepts Learned:
1. Race Condition - when outcome depends on thread scheduling
2. Critical Section - code accessing shared resources
3. Atomicity - operation appears to happen all at once
4. Read-Modify-Write - common source of race conditions
5. Data Corruption - incorrect results due to race conditions
6. Lost Updates - when concurrent writes overwrite each other
7. Consistency - maintaining invariants across multiple variables

Key Points To Remember:
1. counter++ is NOT atomic - it's actually 3 operations
   a) Read value from memory
   b) Increment in register
   c) Write back to memory

2. Race conditions are non-deterministic - may not always occur
   - Depends on CPU scheduling
   - May work fine in testing, fail in production
   - Harder to debug than regular bugs

3. Race conditions lead to:
   - Lost updates (writes overwritten)
   - Torn reads (reading partial updates)
   - Data corruption
   - Inconsistent state

4. Prevention methods:
   - Mutex/Locks
   - Semaphores
   - Atomic operations
   - Message passing
   - Avoiding shared state

5. Even simple operations like i++ are not atomic!

Race Condition Conditions (all 3 must be true):
1. Shared mutable state (global/shared variables)
2. Multiple threads accessing it
3. At least one thread writing
If any condition is false, no race condition possible

Common Race Condition Patterns:
1. Check-then-act
   if(resource_available) {  // Check
       use_resource();        // Act - race here!
   }

2. Read-modify-write
   counter++;  // Read, modify, write - race!

3. Compound operations
   x = 1;  // Another thread may read between
   y = 1;  // these two statements

Common Interview Questions:
1. What is a race condition?
   - When program behavior depends on relative timing of threads
   - Occurs when threads access shared data without synchronization

2. When does a race condition occur?
   - Shared data + concurrent access + at least one write + no sync

3. Why is counter++ not atomic?
   - Three operations: load, increment, store
   - Thread switch can occur between them

4. How to detect race conditions?
   - Thread sanitizers (TSan)
   - Code review
   - Stress testing with many threads
   - Static analysis tools

5. How to prevent race conditions?
   - Use mutex/locks for critical sections
   - Use atomic operations
   - Avoid shared mutable state
   - Use higher-level constructs (channels, actors)

6. What is the difference between race condition and data race?
   - Data race: Concurrent access to same memory location, at least one write, no sync
   - Race condition: Broader - any timing-dependent bug

7. Can read-only operations have race conditions?
   - No, if ALL threads only read, no race condition
   - But reading inconsistent state written by others can cause bugs

Interview Tips:
- Draw timeline diagram showing thread interleaving
- Explain with concrete example (counter++)
- Show both problem and solution
- Mention tools like valgrind, thread sanitizer
- Discuss prevention strategies
- Explain why testing alone can't find all race conditions

Real-World Examples:
1. Bank account: Two withdrawals at same time
2. Airline booking: Two people booking last seat
3. Shopping cart: Checkout with concurrent updates
4. Cache invalidation: Stale data across threads

Debugging Race Conditions:
1. Hard to reproduce - timing dependent
2. Heisenbugs - disappear when debugging
3. Use thread sanitizers (gcc -fsanitize=thread)
4. Add logging (but may change timing!)
5. Stress test with many threads
6. Code review and static analysis

Compilation:
gcc 04_race_condition.c -pthread -o 04_race_condition

For detecting races (optional):
gcc -fsanitize=thread -g 04_race_condition.c -pthread -o 04_race_condition

Execution:
./04_race_condition

Expected Output:
- Test 1 shows lost updates without mutex
- Test 1 shows correct count with mutex
- Test 2 shows inconsistent point updates without mutex
- Test 2 shows consistent point with mutex
- Numbers vary between runs (non-deterministic)
*/
