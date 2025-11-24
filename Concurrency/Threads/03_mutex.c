#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// ===== MUTEX (Mutual Exclusion) FOR THREAD SYNCHRONIZATION =====
// Platform: Linux (POSIX Threads)
// Compile: gcc 03_mutex.c -pthread -o 03_mutex
// Run: ./03_mutex

// Shared resource (global variable)
int shared_counter = 0;

// Mutex for protecting shared resource
pthread_mutex_t mutex;

// Thread function WITHOUT mutex protection (unsafe)
void* increment_without_mutex(void* arg) {
    int iterations = *((int*)arg);
    
    for(int i = 0; i < iterations; i++) {
        // CRITICAL SECTION - Race condition possible here!
        int temp = shared_counter;
        temp = temp + 1;
        shared_counter = temp;
        // If another thread modifies shared_counter here, we lose updates
    }
    
    return NULL;
}

// Thread function WITH mutex protection (safe)
void* increment_with_mutex(void* arg) {
    int iterations = *((int*)arg);
    
    for(int i = 0; i < iterations; i++) {
        // Lock the mutex before accessing shared resource
        pthread_mutex_lock(&mutex);
        
        // CRITICAL SECTION - Protected by mutex
        int temp = shared_counter;
        temp = temp + 1;
        shared_counter = temp;
        
        // Unlock the mutex after accessing shared resource
        pthread_mutex_unlock(&mutex);
    }
    
    return NULL;
}

// Example: Bank account with deposit/withdraw
typedef struct {
    int balance;
    pthread_mutex_t lock;
} BankAccount;

void* deposit(void* arg) {
    BankAccount* account = (BankAccount*)arg;
    
    for(int i = 0; i < 5; i++) {
        pthread_mutex_lock(&account->lock);
        
        int old_balance = account->balance;
        account->balance += 100;
        printf("Deposit: $100 | Old: $%d -> New: $%d\n", 
               old_balance, account->balance);
        
        pthread_mutex_unlock(&account->lock);
        usleep(100000);  // 100ms delay
    }
    
    return NULL;
}

void* withdraw(void* arg) {
    BankAccount* account = (BankAccount*)arg;
    
    for(int i = 0; i < 5; i++) {
        pthread_mutex_lock(&account->lock);
        
        if(account->balance >= 50) {
            int old_balance = account->balance;
            account->balance -= 50;
            printf("Withdraw: $50 | Old: $%d -> New: $%d\n", 
                   old_balance, account->balance);
        } else {
            printf("Withdraw failed: Insufficient balance ($%d)\n", 
                   account->balance);
        }
        
        pthread_mutex_unlock(&account->lock);
        usleep(150000);  // 150ms delay
    }
    
    return NULL;
}

int main() {
    printf("========== MUTEX DEMONSTRATION ==========\n\n");
    
    // Example 1: Race condition WITHOUT mutex
    printf("--- Example 1: WITHOUT Mutex (Race Condition) ---\n");
    shared_counter = 0;
    pthread_t t1, t2;
    int iterations = 100000;
    
    pthread_create(&t1, NULL, increment_without_mutex, &iterations);
    pthread_create(&t2, NULL, increment_without_mutex, &iterations);
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    
    printf("Expected counter value: %d\n", iterations * 2);
    printf("Actual counter value: %d\n", shared_counter);
    printf("Lost updates: %d\n\n", (iterations * 2) - shared_counter);
    
    // Example 2: Thread-safe WITH mutex
    printf("--- Example 2: WITH Mutex (Thread-Safe) ---\n");
    shared_counter = 0;
    
    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);
    
    pthread_create(&t1, NULL, increment_with_mutex, &iterations);
    pthread_create(&t2, NULL, increment_with_mutex, &iterations);
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    
    printf("Expected counter value: %d\n", iterations * 2);
    printf("Actual counter value: %d\n", shared_counter);
    printf("Lost updates: %d\n\n", (iterations * 2) - shared_counter);
    
    // Destroy mutex when done
    pthread_mutex_destroy(&mutex);
    
    // Example 3: Bank account simulation
    printf("--- Example 3: Bank Account (Deposit/Withdraw) ---\n");
    BankAccount account;
    account.balance = 1000;
    pthread_mutex_init(&account.lock, NULL);
    
    pthread_t depositor, withdrawer;
    
    pthread_create(&depositor, NULL, deposit, &account);
    pthread_create(&withdrawer, NULL, withdraw, &account);
    
    pthread_join(depositor, NULL);
    pthread_join(withdrawer, NULL);
    
    printf("\nFinal balance: $%d\n", account.balance);
    printf("Expected: $1000 + (5 * $100) - (5 * $50) = $1250\n");
    
    pthread_mutex_destroy(&account.lock);
    
    printf("\nAll examples completed!\n");
    
    return 0;
}

/*
Concepts Learned:
1. Mutex (Mutual Exclusion) - synchronization primitive
2. Critical section - code that accesses shared resources
3. Race condition - multiple threads accessing shared data unsafely
4. pthread_mutex_t - mutex data type
5. pthread_mutex_init() - initialize mutex
6. pthread_mutex_lock() - acquire lock (blocking)
7. pthread_mutex_unlock() - release lock
8. pthread_mutex_destroy() - cleanup mutex
9. Lost updates problem when threads interfere

Key Points To Remember:
1. Mutex ensures only ONE thread executes critical section at a time
2. pthread_mutex_lock() blocks if mutex is already locked
3. Always unlock after critical section - or deadlock may occur
4. Lock and unlock should be in same function for clarity
5. Initialize mutex before use: pthread_mutex_init()
6. Destroy mutex when done: pthread_mutex_destroy()
7. Mutex can be static: pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
8. Keep critical sections as small as possible for performance

Mutex Lifecycle:
1. Declaration: pthread_mutex_t mutex;
2. Initialization: pthread_mutex_init(&mutex, NULL);
3. Lock: pthread_mutex_lock(&mutex);
4. Critical section (protected code)
5. Unlock: pthread_mutex_unlock(&mutex);
6. Destroy: pthread_mutex_destroy(&mutex);

Race Condition Example:
Thread 1                    Thread 2
--------                    --------
Read counter (0)            
counter = 0 + 1 = 1        Read counter (0)
Write counter (1)          counter = 0 + 1 = 1
                           Write counter (1)

Result: Counter = 1 (should be 2) - Lost update!

With Mutex:
Thread 1                    Thread 2
--------                    --------
Lock mutex                  (waits)
Read counter (0)            (waits)
counter = 0 + 1 = 1        (waits)
Write counter (1)          (waits)
Unlock mutex               Lock mutex
                           Read counter (1)
                           counter = 1 + 1 = 2
                           Write counter (2)
                           Unlock mutex

Result: Counter = 2 (correct!)

Common Interview Questions:
1. What is a mutex?
   - Mutual exclusion lock that ensures only one thread accesses critical section

2. What is a race condition?
   - When multiple threads access shared data concurrently, leading to unpredictable results

3. What happens if you forget to unlock a mutex?
   - Deadlock! Other threads waiting for that mutex will block forever

4. Difference between mutex and semaphore?
   - Mutex: Binary (locked/unlocked), ownership (same thread locks/unlocks)
   - Semaphore: Can have count > 1, no ownership concept

5. What is a critical section?
   - Code segment that accesses shared resources and must be protected

6. Can same thread lock a mutex twice?
   - NO! Default mutex causes deadlock. Use recursive mutex for this.

7. What is the cost of using mutex?
   - Performance overhead due to context switching and blocking
   - Keep critical sections small

Interview Tips:
- Always explain why race conditions occur
- Show example with and without mutex
- Mention deadlock risks
- Explain when to use mutex vs other primitives
- Discuss performance implications

Common Pitfalls:
1. Forgetting to unlock - causes deadlock
2. Unlocking wrong mutex
3. Accessing shared data outside critical section
4. Holding lock too long - poor performance
5. Not initializing or destroying mutex properly

Best Practices:
1. Always pair lock with unlock
2. Use RAII pattern in C++ (not applicable in C)
3. Keep critical sections minimal
4. Avoid nested locks (can cause deadlock)
5. Document which mutex protects which data
6. Consider using pthread_mutex_trylock() for non-blocking attempt

Compilation:
gcc 03_mutex.c -pthread -o 03_mutex

Execution:
./03_mutex

Expected Output:
- Example 1 shows lost updates without mutex
- Example 2 shows correct count with mutex
- Example 3 shows realistic bank account scenario
- Final balance matches expected value
*/
