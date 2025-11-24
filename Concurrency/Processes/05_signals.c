#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

// ===== SIGNAL HANDLING =====
// Platform: Linux (POSIX)
// Compile: gcc 05_signals.c -o 05_signals
// Run: ./05_signals

// Signals are software interrupts sent to processes
// Used for: notification, termination, process control
// Common signals: SIGINT (Ctrl+C), SIGTERM, SIGKILL, SIGCHLD

// Signal handler for SIGINT (Ctrl+C)
void sigint_handler(int signum) {
    printf("\n[HANDLER] Caught SIGINT (signal %d)\n", signum);
    printf("[HANDLER] Press Ctrl+C again to exit, or wait...\n");
}

// Signal handler for SIGUSR1 (user-defined)
void sigusr1_handler(int signum) {
    printf("\n[HANDLER] Received SIGUSR1 (signal %d)\n", signum);
    printf("[HANDLER] Custom user signal received!\n");
}

// Signal handler for SIGCHLD (child terminated)
void sigchld_handler(int signum) {
    printf("\n[HANDLER] Child process terminated (SIGCHLD)\n");
    
    // Reap zombie child
    while(waitpid(-1, NULL, WNOHANG) > 0);
}

// Signal handler that counts signals
int signal_count = 0;

void counting_handler(int signum) {
    signal_count++;
    printf("[HANDLER] Signal received! Count: %d\n", signal_count);
}

int main() {
    printf("========== SIGNAL HANDLING ==========\n\n");
    
    // === Example 1: Catching SIGINT (Ctrl+C) ===
    printf("--- Example 1: Catching SIGINT (Ctrl+C) ---\n");
    printf("Process PID: %d\n", getpid());
    printf("Try pressing Ctrl+C...\n");
    printf("Waiting for 5 seconds...\n\n");
    
    // Register signal handler
    signal(SIGINT, sigint_handler);
    
    sleep(5);
    
    printf("5 seconds passed without Ctrl+C\n\n");
    
    // Reset to default handler
    signal(SIGINT, SIG_DFL);
    
    // === Example 2: Sending signals between processes ===
    printf("--- Example 2: Parent sends SIGUSR1 to Child ---\n");
    
    pid_t pid = fork();
    
    if(pid == 0) {
        // Child process
        printf("CHILD: PID = %d\n", getpid());
        printf("CHILD: Installing SIGUSR1 handler...\n");
        
        signal(SIGUSR1, sigusr1_handler);
        
        printf("CHILD: Waiting for signal from parent...\n");
        
        // Pause until signal received
        pause();
        
        printf("CHILD: Signal handled, exiting\n");
        exit(0);
    }
    else {
        // Parent process
        sleep(1);  // Give child time to setup
        
        printf("PARENT: Sending SIGUSR1 to child (PID %d)...\n", pid);
        
        // Send signal to child
        kill(pid, SIGUSR1);
        
        wait(NULL);  // Wait for child
        printf("PARENT: Child finished\n\n");
    }
    
    // === Example 3: SIGCHLD handler (async child notification) ===
    printf("--- Example 3: SIGCHLD Handler ---\n");
    
    // Install SIGCHLD handler
    signal(SIGCHLD, sigchld_handler);
    
    pid = fork();
    
    if(pid == 0) {
        printf("CHILD: Running for 2 seconds...\n");
        sleep(2);
        printf("CHILD: Exiting\n");
        exit(0);
    }
    else {
        printf("PARENT: Child created, doing other work...\n");
        
        // Parent can do other work, SIGCHLD will notify when child exits
        for(int i = 0; i < 5; i++) {
            printf("PARENT: Working... %d\n", i);
            sleep(1);
        }
        
        // No need for wait() here, SIGCHLD handler already reaped child
        printf("PARENT: Done\n\n");
    }
    
    // Reset handler
    signal(SIGCHLD, SIG_DFL);
    
    // === Example 4: Ignoring signals ===
    printf("--- Example 4: Ignoring SIGINT ---\n");
    printf("SIGINT (Ctrl+C) will be ignored for 5 seconds...\n");
    
    // Ignore SIGINT
    signal(SIGINT, SIG_IGN);
    
    printf("Try pressing Ctrl+C now (it won't work)...\n");
    sleep(5);
    
    printf("Restoring default SIGINT handler\n\n");
    signal(SIGINT, SIG_DFL);
    
    // === Example 5: Signal mask (blocking signals) ===
    printf("--- Example 5: Signal Counting with Multiple Sends ---\n");
    
    signal(SIGUSR1, counting_handler);
    signal_count = 0;
    
    pid = fork();
    
    if(pid == 0) {
        // Child sends multiple signals to parent
        sleep(1);
        
        pid_t parent_pid = getppid();
        
        printf("CHILD: Sending 5 signals to parent...\n");
        for(int i = 0; i < 5; i++) {
            kill(parent_pid, SIGUSR1);
            usleep(500000);  // 500ms between signals
        }
        
        exit(0);
    }
    else {
        // Parent receives signals
        printf("PARENT: Waiting for signals...\n");
        
        // Keep running while child is alive
        wait(NULL);
        
        printf("PARENT: Child finished\n");
        printf("PARENT: Total signals received: %d\n\n", signal_count);
    }
    
    // === Example 6: Alarm signal (SIGALRM) ===
    printf("--- Example 6: SIGALRM (Timer) ---\n");
    
    void alarm_handler(int signum) {
        printf("[ALARM] Time's up! Received SIGALRM\n");
    }
    
    signal(SIGALRM, alarm_handler);
    
    printf("Setting alarm for 3 seconds...\n");
    alarm(3);  // Send SIGALRM after 3 seconds
    
    printf("Waiting...\n");
    pause();  // Wait for signal
    
    printf("Alarm handled\n\n");
    
    printf("========== SUMMARY ==========\n");
    printf("Signals provide asynchronous notifications\n");
    printf("Handlers allow custom response to signals\n");
    printf("Common signals: SIGINT, SIGTERM, SIGKILL, SIGCHLD\n");
    
    return 0;
}

/*
Concepts Learned:
1. Signals - software interrupts for process notification
2. signal() - register signal handler function
3. kill() - send signal to process
4. raise() - send signal to self
5. pause() - suspend until signal received
6. alarm() - schedule SIGALRM signal
7. Signal handlers - custom functions to handle signals
8. SIG_DFL - default signal action
9. SIG_IGN - ignore signal

Key Points To Remember:
1. Signals are asynchronous - can arrive anytime

2. Signal handler signature:
   void handler(int signum) { ... }

3. Common signals:
   SIGINT  (2)  - Interrupt (Ctrl+C)
   SIGTERM (15) - Termination request
   SIGKILL (9)  - Kill (cannot be caught!)
   SIGCHLD (17) - Child terminated
   SIGUSR1 (10) - User-defined signal 1
   SIGUSR2 (12) - User-defined signal 2
   SIGALRM (14) - Alarm clock

4. Signal actions:
   - Default (SIG_DFL)
   - Ignore (SIG_IGN)
   - Custom handler

5. Some signals cannot be caught:
   - SIGKILL (9)
   - SIGSTOP (19)

6. Signal handlers should be simple and fast
   - Avoid complex operations
   - Set flags, don't do heavy work

Signal System Calls:
Function              | Purpose
----------------------|----------------------------------
signal(sig, handler)  | Register signal handler
kill(pid, sig)        | Send signal to process
raise(sig)            | Send signal to self
alarm(seconds)        | Schedule SIGALRM
pause()               | Wait for signal
sigaction()           | Advanced signal handling

Common Signals:
Signal   | Number | Default Action | Can Catch?
---------|--------|----------------|------------
SIGINT   | 2      | Terminate      | Yes
SIGQUIT  | 3      | Core dump      | Yes
SIGKILL  | 9      | Terminate      | NO
SIGSEGV  | 11     | Core dump      | Yes
SIGTERM  | 15     | Terminate      | Yes
SIGCHLD  | 17     | Ignore         | Yes
SIGCONT  | 18     | Continue       | Yes
SIGSTOP  | 19     | Stop           | NO

Signal Handler Rules:
1. Keep it simple and short
2. Only call async-signal-safe functions
3. Don't use global variables (or use volatile sig_atomic_t)
4. Handler can be interrupted by another signal
5. Some functions are not safe in handlers (printf, malloc, etc.)

Common Interview Questions:
1. What is a signal?
   - Software interrupt sent to process for notification

2. How to send signal to process?
   - kill(pid, signal_num)
   - From terminal: kill -SIGNAL pid

3. Which signals cannot be caught?
   - SIGKILL (9) and SIGSTOP (19)

4. Difference between SIGTERM and SIGKILL?
   - SIGTERM: can be caught, graceful shutdown
   - SIGKILL: cannot be caught, immediate termination

5. What is SIGCHLD used for?
   - Notify parent when child process terminates
   - Used for async child reaping

6. How to ignore a signal?
   - signal(SIGINT, SIG_IGN);

7. What is pause() used for?
   - Suspend process until signal received

8. Can signal handler call printf()?
   - Technically no (not async-signal-safe)
   - Works in practice but not guaranteed safe

9. What happens if signal arrives during system call?
   - System call interrupted, returns with errno=EINTR
   - May need to restart system call

Interview Tips:
- Know common signal numbers
- Explain SIGKILL vs SIGTERM difference
- Show understanding of async nature
- Mention signal handler safety issues
- Discuss real-world uses (graceful shutdown)

Signal Safety:
Async-Signal-Safe Functions (safe in handlers):
- write(), read()
- _exit()
- waitpid()
- signal()
- kill()

NOT Safe (avoid in handlers):
- printf(), fprintf()
- malloc(), free()
- pthread functions
- Most library functions

Common Pitfalls:
1. Calling non-async-signal-safe functions in handler
2. Not handling interrupted system calls
3. Race conditions with global variables
4. Forgetting that SIGKILL cannot be caught
5. Not reaping children in SIGCHLD handler

Best Practices:
1. Keep signal handlers minimal
2. Use sigaction() instead of signal() for robustness
3. Set flags in handlers, check in main loop
4. Handle EINTR from interrupted system calls
5. Install SIGCHLD handler to reap children async

Real-World Usage:
1. Graceful shutdown (SIGTERM)
2. Configuration reload (SIGUSR1)
3. Ctrl+C handling (SIGINT)
4. Child process management (SIGCHLD)
5. Timeouts (SIGALRM)
6. Debugging (SIGSEGV, SIGABRT)

Signal vs Other IPC:
Mechanism    | Use Case
-------------|----------------------------------
Signals      | Simple notifications, control
Pipes        | Data transfer
Message Queue| Complex messages
Shared Memory| High-performance data sharing

Terminal Signals:
Ctrl+C  -> SIGINT  (interrupt)
Ctrl+\  -> SIGQUIT (quit with core dump)
Ctrl+Z  -> SIGTSTP (suspend)

Compilation:
gcc 05_signals.c -o 05_signals

Execution:
./05_signals

Expected Output:
- Example 1: Can intercept Ctrl+C
- Example 2: Parent sends SIGUSR1 to child
- Example 3: SIGCHLD notifies parent async
- Example 4: SIGINT ignored for 5 seconds
- Example 5: Multiple signals counted
- Example 6: Alarm triggers after 3 seconds

Interactive Testing:
- Try pressing Ctrl+C during Example 1
- Observe async notification in Example 3
- Ctrl+C doesn't work in Example 4
*/
