#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

// ===== PASSING ARGUMENTS TO THREADS =====
// Platform: Linux (POSIX Threads)
// Compile: gcc 02_thread_with_arguments.c -pthread -o 02_thread_with_arguments
// Run: ./02_thread_with_arguments

// Example 1: Passing single integer argument
void* print_number(void* arg) {
    // Cast void* back to int*
    int num = *((int*)arg);
    printf("Thread received number: %d\n", num);
    printf("Square: %d\n", num * num);
    return NULL;
}

// Example 2: Passing string argument
void* print_message(void* arg) {
    char* message = (char*)arg;
    printf("Thread received message: %s\n", message);
    return NULL;
}

// Example 3: Passing struct for multiple values
struct ThreadData {
    int id;
    char name[50];
    int value;
};

void* process_data(void* arg) {
    struct ThreadData* data = (struct ThreadData*)arg;
    
    printf("\n--- Thread %d ---\n", data->id);
    printf("Name: %s\n", data->name);
    printf("Value: %d\n", data->value);
    printf("Processing...\n");
    sleep(1);
    printf("Thread %d completed\n", data->id);
    
    return NULL;
}

// Example 4: Thread returning a value
void* calculate_sum(void* arg) {
    int n = *((int*)arg);
    int* result = (int*)malloc(sizeof(int));
    
    *result = 0;
    for(int i = 1; i <= n; i++) {
        *result += i;
    }
    
    printf("Thread calculated sum of 1 to %d\n", n);
    
    // Return the result (caller must free this memory)
    return (void*)result;
}

// Example 5: Multiple threads with array of arguments
void* worker_thread(void* arg) {
    int thread_num = *((int*)arg);
    printf("Worker thread %d starting...\n", thread_num);
    
    // Simulate work
    sleep(thread_num);
    
    printf("Worker thread %d finished\n", thread_num);
    return NULL;
}

int main() {
    printf("========== PASSING ARGUMENTS TO THREADS ==========\n\n");
    
    // Example 1: Single integer
    printf("--- Example 1: Single Integer ---\n");
    pthread_t t1;
    int number = 42;
    pthread_create(&t1, NULL, print_number, (void*)&number);
    pthread_join(t1, NULL);
    
    // Example 2: String
    printf("\n--- Example 2: String Argument ---\n");
    pthread_t t2;
    char message[] = "Hello from main thread!";
    pthread_create(&t2, NULL, print_message, (void*)message);
    pthread_join(t2, NULL);
    
    // Example 3: Struct with multiple values
    printf("\n--- Example 3: Struct with Multiple Values ---\n");
    pthread_t threads[3];
    struct ThreadData data[3];
    
    for(int i = 0; i < 3; i++) {
        data[i].id = i + 1;
        snprintf(data[i].name, 50, "Thread-%d", i + 1);
        data[i].value = (i + 1) * 100;
        
        pthread_create(&threads[i], NULL, process_data, (void*)&data[i]);
    }
    
    // Wait for all threads
    for(int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // Example 4: Getting return value from thread
    printf("\n--- Example 4: Thread Return Value ---\n");
    pthread_t t4;
    int n = 100;
    void* return_value;
    
    pthread_create(&t4, NULL, calculate_sum, (void*)&n);
    pthread_join(t4, &return_value);  // Get return value
    
    int sum = *((int*)return_value);
    printf("Main thread received result: %d\n", sum);
    
    // Important: Free the memory allocated by thread
    free(return_value);
    
    // Example 5: Multiple worker threads
    printf("\n--- Example 5: Multiple Worker Threads ---\n");
    pthread_t workers[5];
    int worker_ids[5];
    
    for(int i = 0; i < 5; i++) {
        worker_ids[i] = i + 1;
        pthread_create(&workers[i], NULL, worker_thread, (void*)&worker_ids[i]);
    }
    
    // Join all workers
    for(int i = 0; i < 5; i++) {
        pthread_join(workers[i], NULL);
    }
    
    printf("\nAll examples completed successfully!\n");
    
    return 0;
}

/*
Concepts Learned:
1. Passing arguments to threads using void* pointer
2. Type casting: void* to specific type and back
3. Passing different data types: int, string, struct
4. Retrieving return values from threads using pthread_join()
5. Memory management: malloc/free for thread return values
6. Array of thread identifiers for multiple threads
7. Importance of keeping argument data valid until thread completes

Key Points To Remember:
1. Thread function parameter is void*, must cast to actual type
2. Pass address of variable: pthread_create(..., (void*)&variable)
3. In thread function, cast back: type var = *((type*)arg)
4. For multiple values, use struct or array
5. Arguments must remain valid until thread accesses them
6. DANGER: Don't pass address of local variables that go out of scope
7. Return values must be allocated on heap (malloc), not stack
8. Caller must free memory allocated by thread
9. pthread_join() second parameter receives return value

Common Pitfalls:
1. Passing stack variables that go out of scope
   WRONG:
   for(int i=0; i<5; i++) {
       int x = i;  // x goes out of scope!
       pthread_create(&t[i], NULL, func, &x);
   }
   
   CORRECT:
   int arr[5];
   for(int i=0; i<5; i++) {
       arr[i] = i;  // Array persists
       pthread_create(&t[i], NULL, func, &arr[i]);
   }

2. Not freeing memory returned by threads
3. Race conditions when multiple threads access same variable

Common Interview Questions:
1. How do you pass arguments to a thread?
   - Use fourth parameter of pthread_create() as void*
   - Cast your data to void*, thread function casts it back

2. Can you pass multiple arguments?
   - Yes, use struct or array containing all arguments

3. How to return a value from a thread?
   - Return void* from thread function
   - Use pthread_join() second parameter to retrieve it
   - Remember to allocate on heap and free after use

4. What happens if you pass a local variable's address?
   - Undefined behavior! Variable may be destroyed before thread uses it

5. Why use void* for arguments?
   - Generic interface - works with any data type
   - Allows flexibility in what you pass

Interview Tips:
- Always explain memory safety when passing arguments
- Mention the pitfall of local variable scope
- Explain heap vs stack allocation for return values
- Demonstrate understanding of type casting
- Show awareness of memory leaks

Best Practices:
1. Use struct for multiple related arguments
2. Ensure argument data persists until thread completes
3. Always free malloc'd return values
4. Validate casts and check for NULL
5. Document what each thread expects and returns

Compilation:
gcc 02_thread_with_arguments.c -pthread -o 02_thread_with_arguments

Execution:
./02_thread_with_arguments

Expected Output:
- Each example demonstrates different argument passing method
- All threads receive and process their arguments correctly
- Return value successfully retrieved from calculate_sum thread
- No memory leaks or segmentation faults
*/
