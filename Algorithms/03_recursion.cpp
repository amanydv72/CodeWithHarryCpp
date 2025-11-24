#include<iostream>
using namespace std;

// ===== FACTORIAL =====
// Product of all positive integers less than or equal to n
// Time Complexity: O(n)
// Space Complexity: O(n) for recursion stack

// Recursive approach
long long factorialRecursive(int n){
    // Base case: factorial of 0 and 1 is 1
    if(n == 0 || n == 1){
        return 1;
    }
    
    // Recursive case: n! = n * (n-1)!
    return n * factorialRecursive(n - 1);
}

// Iterative approach (more efficient - no stack space)
long long factorialIterative(int n){
    long long result = 1;
    
    for(int i = 2; i <= n; i++){
        result *= i;
    }
    
    return result;
}

// ===== FIBONACCI SERIES =====
// Each number is sum of previous two: 0, 1, 1, 2, 3, 5, 8, 13...
// F(n) = F(n-1) + F(n-2)

// Recursive approach (Simple but inefficient)
// Time Complexity: O(2^n) - Exponential!
// Space Complexity: O(n)
int fibonacciRecursive(int n){
    // Base cases
    if(n == 0) return 0;
    if(n == 1) return 1;
    
    // Recursive case
    return fibonacciRecursive(n-1) + fibonacciRecursive(n-2);
}

// Iterative approach (Much more efficient)
// Time Complexity: O(n)
// Space Complexity: O(1)
int fibonacciIterative(int n){
    if(n == 0) return 0;
    if(n == 1) return 1;
    
    int prev2 = 0;                  // F(0)
    int prev1 = 1;                  // F(1)
    int current;
    
    for(int i = 2; i <= n; i++){
        current = prev1 + prev2;    // F(i) = F(i-1) + F(i-2)
        prev2 = prev1;              // Shift values
        prev1 = current;
    }
    
    return current;
}

// ===== GCD (Greatest Common Divisor) =====
// Largest positive integer that divides both numbers
// Using Euclidean Algorithm
// Time Complexity: O(log(min(a,b)))
// Space Complexity: O(log(min(a,b))) for recursion

// Recursive approach
int gcdRecursive(int a, int b){
    // Base case: GCD(a, 0) = a
    if(b == 0){
        return a;
    }
    
    // Recursive case: GCD(a, b) = GCD(b, a % b)
    return gcdRecursive(b, a % b);
}

// Iterative approach
int gcdIterative(int a, int b){
    while(b != 0){
        int temp = b;
        b = a % b;
        a = temp;
    }
    
    return a;
}

// ===== POWER FUNCTION =====
// Calculate x^n
// Optimized using divide and conquer

// Naive recursive approach
// Time Complexity: O(n)
long long powerNaive(int x, int n){
    if(n == 0) return 1;
    return x * powerNaive(x, n-1);
}

// Optimized recursive approach (Fast Exponentiation)
// Time Complexity: O(log n)
// Space Complexity: O(log n)
long long powerOptimized(int x, int n){
    // Base case
    if(n == 0) return 1;
    
    // Calculate half power
    long long halfPower = powerOptimized(x, n/2);
    
    // If n is even: x^n = (x^(n/2))^2
    if(n % 2 == 0){
        return halfPower * halfPower;
    }
    // If n is odd: x^n = x * (x^(n/2))^2
    else{
        return x * halfPower * halfPower;
    }
}

// ===== TOWER OF HANOI =====
// Classic recursion problem
// Move n disks from source to destination using auxiliary peg
// Time Complexity: O(2^n)
// Space Complexity: O(n)

void towerOfHanoi(int n, char source, char destination, char auxiliary){
    // Base case: Only one disk
    if(n == 1){
        cout<<"Move disk 1 from "<<source<<" to "<<destination<<endl;
        return;
    }
    
    // Step 1: Move n-1 disks from source to auxiliary using destination
    towerOfHanoi(n-1, source, auxiliary, destination);
    
    // Step 2: Move the largest disk from source to destination
    cout<<"Move disk "<<n<<" from "<<source<<" to "<<destination<<endl;
    
    // Step 3: Move n-1 disks from auxiliary to destination using source
    towerOfHanoi(n-1, auxiliary, destination, source);
}

// ===== SUM OF DIGITS =====
// Calculate sum of all digits in a number
// Time Complexity: O(log n) where n is the number
// Space Complexity: O(log n)

int sumOfDigits(int n){
    // Base case
    if(n == 0) return 0;
    
    // Recursive case: last digit + sum of remaining digits
    return (n % 10) + sumOfDigits(n / 10);
}

// ===== CHECK PALINDROME =====
// Check if string is palindrome using recursion
// Time Complexity: O(n)
// Space Complexity: O(n)

bool isPalindrome(string str, int start, int end){
    // Base case: single character or no characters
    if(start >= end) return true;
    
    // Check if first and last characters match
    if(str[start] != str[end]) return false;
    
    // Recursively check remaining string
    return isPalindrome(str, start + 1, end - 1);
}

// ===== BINARY SEARCH (Recursive) =====
// Already covered in searching algorithms, included here for completeness
int binarySearch(int arr[], int left, int right, int target){
    if(left > right) return -1;
    
    int mid = left + (right - left) / 2;
    
    if(arr[mid] == target) return mid;
    
    if(arr[mid] > target)
        return binarySearch(arr, left, mid-1, target);
    else
        return binarySearch(arr, mid+1, right, target);
}

int main(){
    cout<<"========== RECURSION EXAMPLES =========="<<endl;
    
    // Factorial
    cout<<"\n--- Factorial ---"<<endl;
    int num = 5;
    cout<<"Factorial of "<<num<<" (Recursive): "<<factorialRecursive(num)<<endl;
    cout<<"Factorial of "<<num<<" (Iterative): "<<factorialIterative(num)<<endl;
    
    // Fibonacci
    cout<<"\n--- Fibonacci Series ---"<<endl;
    int n = 10;
    cout<<"First "<<n<<" Fibonacci numbers (Iterative):"<<endl;
    for(int i = 0; i < n; i++){
        cout<<fibonacciIterative(i)<<" ";
    }
    cout<<endl;
    
    cout<<"10th Fibonacci number (Recursive): "<<fibonacciRecursive(10)<<endl;
    cout<<"10th Fibonacci number (Iterative): "<<fibonacciIterative(10)<<endl;
    
    // GCD
    cout<<"\n--- GCD (Greatest Common Divisor) ---"<<endl;
    int a = 48, b = 18;
    cout<<"GCD of "<<a<<" and "<<b<<" (Recursive): "<<gcdRecursive(a, b)<<endl;
    cout<<"GCD of "<<a<<" and "<<b<<" (Iterative): "<<gcdIterative(a, b)<<endl;
    
    // Power
    cout<<"\n--- Power Function ---"<<endl;
    int base = 2, exp = 10;
    cout<<base<<"^"<<exp<<" (Naive): "<<powerNaive(base, exp)<<endl;
    cout<<base<<"^"<<exp<<" (Optimized): "<<powerOptimized(base, exp)<<endl;
    
    // Tower of Hanoi
    cout<<"\n--- Tower of Hanoi ---"<<endl;
    int disks = 3;
    cout<<"Solving Tower of Hanoi with "<<disks<<" disks:"<<endl;
    towerOfHanoi(disks, 'A', 'C', 'B');
    
    // Sum of Digits
    cout<<"\n--- Sum of Digits ---"<<endl;
    int number = 12345;
    cout<<"Sum of digits of "<<number<<": "<<sumOfDigits(number)<<endl;
    
    // Palindrome Check
    cout<<"\n--- Palindrome Check ---"<<endl;
    string str1 = "racecar";
    string str2 = "hello";
    cout<<str1<<" is palindrome: "<<(isPalindrome(str1, 0, str1.length()-1) ? "Yes" : "No")<<endl;
    cout<<str2<<" is palindrome: "<<(isPalindrome(str2, 0, str2.length()-1) ? "Yes" : "No")<<endl;
    
    return 0;
}

/*
Concepts Learned:
1. Recursion: Function calling itself to solve smaller subproblems
2. Every recursive function needs a base case to stop recursion
3. Recursive case breaks problem into smaller similar problems
4. Stack space is used for each recursive call
5. Some recursive solutions are elegant but inefficient (Fibonacci)
6. Divide and conquer uses recursion (Power, Binary Search)
7. Tower of Hanoi is classic example of recursion
8. Recursion can often be converted to iteration

Key Points To Remember:
1. Base case prevents infinite recursion
2. Each recursive call should move toward base case
3. Stack overflow can occur with too many recursive calls
4. Tail recursion can be optimized by compiler
5. Time complexity often involves recurrence relations
6. Space complexity includes recursion stack depth
7. Iterative solutions usually more space-efficient
8. Recursion natural for tree/graph traversal

Recursion vs Iteration:
Aspect          | Recursion                | Iteration
----------------|--------------------------|---------------------------
Space           | O(n) stack space         | O(1) usually
Speed           | Slower (function calls)  | Faster
Code            | Often cleaner/simpler    | Sometimes more complex
Memory          | Can cause stack overflow | No such risk
Use when        | Tree/graph problems      | Simple loops

Common Recursive Problems:
1. Factorial: n! = n * (n-1)!
2. Fibonacci: F(n) = F(n-1) + F(n-2)
3. GCD: Euclidean algorithm
4. Power: x^n = x * x^(n-1) or (x^(n/2))^2
5. Tower of Hanoi: Classic problem
6. Tree traversals: Preorder, Inorder, Postorder
7. Backtracking: N-Queens, Sudoku solver

Interview Tips:
- Always identify base case first
- Draw recursion tree to understand flow
- Know how to convert recursion to iteration
- Understand memoization for optimization (Dynamic Programming)
- Practice tree and graph recursion problems
- Know tail recursion optimization
- Fibonacci recursive is O(2^n) - avoid it, use iterative O(n)
- Master backtracking technique for permutations/combinations
*/
